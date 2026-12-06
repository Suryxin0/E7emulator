using System.Text.Json;
using Microsoft.Data.Sqlite;

namespace E7.Server;

internal sealed class AmbiguousHeroException : Exception;

internal sealed class HeroSave
{
    private readonly string connectionString;
    private readonly HashSet<string> profileCodes;

    internal HeroSave(string path, string profile, HeroSeed[] seeds)
    {
        Directory.CreateDirectory(Path.GetDirectoryName(Path.GetFullPath(path))!);
        connectionString = new SqliteConnectionStringBuilder { DataSource = path }.ToString();
        profileCodes = seeds.Select(s => s.HeroId).ToHashSet();
        using var db = Open();
        using var tx = db.BeginTransaction();
        using var sql = db.CreateCommand();
        sql.Transaction = tx;
        sql.CommandText = "CREATE TABLE IF NOT EXISTS account_profile (name TEXT NOT NULL)";
        sql.ExecuteNonQuery();
        sql.CommandText = """
            INSERT INTO account_profile (name)
            SELECT CASE WHEN EXISTS (SELECT 1 FROM sqlite_schema WHERE type='table' AND name='owned_heroes')
                        THEN 'legacy' ELSE $profile END
            WHERE NOT EXISTS (SELECT 1 FROM account_profile);
            """;
        sql.Parameters.AddWithValue("$profile", profile);
        sql.ExecuteNonQuery();
        sql.CommandText = "SELECT name FROM account_profile";
        if (!Equals(sql.ExecuteScalar(), profile))
            throw new InvalidDataException($"Save does not belong to the requested profile '{profile}'.");

        sql.CommandText = """
            SELECT EXISTS (SELECT 1 FROM pragma_table_info('owned_heroes') WHERE name='hero_id')
               AND NOT EXISTS (SELECT 1 FROM pragma_table_info('owned_heroes') WHERE name='instance_id')
            """;
        bool migrate = (long)sql.ExecuteScalar()! != 0;
        if (migrate)
        {
            sql.CommandText = "ALTER TABLE owned_heroes RENAME TO owned_heroes_before_instances";
            sql.ExecuteNonQuery();
        }
        sql.CommandText = """
            CREATE TABLE IF NOT EXISTS owned_heroes (
                instance_id INTEGER PRIMARY KEY AUTOINCREMENT, hero_id TEXT NOT NULL,
                level INTEGER NOT NULL, level_cap INTEGER, skill_enhancements TEXT NOT NULL
            );
            """;
        sql.ExecuteNonQuery();
        if (migrate)
        {
            sql.CommandText = """
                INSERT INTO owned_heroes (instance_id, hero_id, level, level_cap, skill_enhancements)
                SELECT rowid, hero_id, level, level_cap, skill_enhancements FROM owned_heroes_before_instances;
                DROP TABLE owned_heroes_before_instances;
                """;
            sql.ExecuteNonQuery();
        }
        sql.CommandText = """
            INSERT INTO owned_heroes (hero_id, level, level_cap, skill_enhancements)
            SELECT $code, $level, $cap, $skills WHERE NOT EXISTS (SELECT 1 FROM owned_heroes WHERE hero_id=$code)
            """;
        foreach (var seed in seeds)
        {
            sql.Parameters.Clear();
            sql.Parameters.AddWithValue("$code", seed.HeroId);
            sql.Parameters.AddWithValue("$level", seed.Level);
            sql.Parameters.AddWithValue("$cap", (object?)seed.LevelCap ?? DBNull.Value);
            sql.Parameters.AddWithValue("$skills", JsonSerializer.Serialize(seed.SkillEnhancements ?? []));
            sql.ExecuteNonQuery();
        }
        tx.Commit();
    }

    private SqliteConnection Open()
    {
        var db = new SqliteConnection(connectionString);
        db.Open();
        return db;
    }

    private const string SelectHeroes = "SELECT instance_id, hero_id, level, level_cap, skill_enhancements FROM owned_heroes";

    private static OwnedHero Read(SqliteDataReader row) =>
        new(row.GetInt64(0), row.GetString(1), row.GetInt64(2), row.IsDBNull(3) ? null : row.GetInt64(3), row.GetString(4));

    internal List<OwnedHero> Roster()
    {
        using var db = Open();
        using var sql = db.CreateCommand();
        sql.CommandText = SelectHeroes + " ORDER BY hero_id, instance_id";
        using var rows = sql.ExecuteReader();
        var heroes = new List<OwnedHero>();
        while (rows.Read())
            if (profileCodes.Contains(rows.GetString(1)))
                heroes.Add(Read(rows));
        return heroes;
    }

    internal object GetOrSetLevel(long? instanceId, string? code, long? level, Func<OwnedHero, object> render)
    {
        using var db = Open();
        using var tx = level.HasValue ? db.BeginTransaction() : null;
        using var sql = db.CreateCommand();
        sql.Transaction = tx;
        sql.CommandText = SelectHeroes + (instanceId.HasValue ? " WHERE instance_id=$key" : " WHERE hero_id=$key") + " LIMIT 2";
        sql.Parameters.AddWithValue("$key", (object?)instanceId ?? code!);
        OwnedHero hero;
        using (var rows = sql.ExecuteReader())
        {
            if (!rows.Read() || !profileCodes.Contains(rows.GetString(1))) throw new KeyNotFoundException();
            hero = Read(rows);
            if (rows.Read()) throw new AmbiguousHeroException();
        }
        if (level is not long value) return render(hero);
        if (value < 1 || value > hero.LevelCap) throw new ArgumentOutOfRangeException(nameof(level));
        var result = render(hero with { Level = value });
        sql.CommandText = "UPDATE owned_heroes SET level=$level WHERE instance_id=$id";
        sql.Parameters.AddWithValue("$level", value);
        sql.Parameters.AddWithValue("$id", hero.Id);
        sql.ExecuteNonQuery();
        tx!.Commit();
        return result;
    }
}
