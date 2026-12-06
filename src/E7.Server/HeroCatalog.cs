using System.Text.Json;

namespace E7.Server;

internal record HeroDefinition(string Name, string Attribute, string Role, string Zodiac,
    string[] Skills, string Type, int BaseGrade);

internal record OwnedHero(long Id, string Code, long Level, long? LevelCap, string SkillEnhancements);

internal record HeroSeed(string HeroId, long Level, long? LevelCap, Dictionary<string, long>? SkillEnhancements);

internal record HeroCatalog(int ResourceBuild, Dictionary<string, HeroDefinition> Heroes,
    Dictionary<int, long[]> MinimumExp)
{
    internal static readonly JsonSerializerOptions Json = new() { PropertyNamingPolicy = JsonNamingPolicy.SnakeCaseLower };

    internal object Unit(OwnedHero hero)
    {
        var definition = Heroes[hero.Code];
        long? grade = null;
        long? exp = null;
        if (hero.LevelCap is long cap && definition.Type == "character")
        {
            grade = cap / 10;
            var thresholds = MinimumExp[definition.BaseGrade];
            if (cap % 10 != 0 || grade < definition.BaseGrade || grade > 6 ||
                hero.Level < 1 || hero.Level > cap || cap > thresholds.Length)
                throw new InvalidDataException($"Cannot derive experience for {hero.Code} at {hero.Level}/{cap}.");
            exp = thresholds[hero.Level - 1];
        }
        return new { hero.Id, hero.Code, g = grade, exp, hero.Level, hero.LevelCap };
    }

    internal object Detail(OwnedHero hero)
    {
        var definition = Heroes[hero.Code];
        var enhancements = JsonSerializer.Deserialize<Dictionary<string, long>>(hero.SkillEnhancements)
            ?? throw new InvalidDataException("Missing skill enhancement data.");
        if (enhancements.Keys.Except(definition.Skills).Any())
            throw new InvalidDataException($"Unrecognized skill in save for {hero.Code}.");
        string level = hero.Level == hero.LevelCap ? "Max" : hero.Level.ToString();
        return new
        {
            ResourceBuild, HeroId = hero.Code, definition.Name, definition.Attribute, definition.Role, definition.Zodiac,
            hero.Level, hero.LevelCap, LevelDisplay = hero.LevelCap is null ? null : $"Lv. {level}/{hero.LevelCap}",
            Skills = definition.Skills.Select(id => new { id, enhancement = enhancements.TryGetValue(id, out var n) ? (long?)n : null })
        };
    }
}
