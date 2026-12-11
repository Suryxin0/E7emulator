using System.Buffers;
using System.Security.Cryptography;
using System.Text.Json;
using MessagePack;

namespace E7.Server.Gateway;

internal static class StoveLoginResponses
{
    private const long LocalAccountId = 1;
    private const long LocalHeroInstanceId = 1001;
    private const int LocalCharacterNumber = 1;
    private const int ServerBoundaryHour = 3;
    private static readonly DateTimeOffset PrimalTime = new(2018, 1, 1, ServerBoundaryHour, 0, 0, TimeSpan.Zero);

    internal static byte[] BuildChallenge()
    {
        var output = new ArrayBufferWriter<byte>();
        var writer = new MessagePackWriter(output);
        writer.WriteMapHeader(4);
        writer.Write("res");
        writer.Write("ok");
        writer.Write("cookie");
        writer.Write(Convert.ToBase64String(RandomNumberGenerator.GetBytes(32)));
        writer.Write("r1");
        writer.Write(1234);
        writer.Write("r2");
        writer.Write(5678);
        writer.Flush();
        return output.WrittenSpan.ToArray();
    }

    internal static byte[] BuildAccountResponse()
    {
        var now = DateTimeOffset.UtcNow;
        var serverDay = now.AddHours(-ServerBoundaryHour).Date;
        var dayId = (serverDay - PrimalTime.Date).Days + 1;
        using var defaults = JsonDocument.Parse(File.ReadAllBytes(ResourcePath("stove-login-account-data-build28.json")));
        var fields = defaults.RootElement.EnumerateObject().ToArray();
        var output = new ArrayBufferWriter<byte>();
        var writer = new MessagePackWriter(output);

        writer.WriteMapHeader(5);
        writer.Write("res");
        writer.Write("ok");
        writer.Write("id");
        writer.Write(LocalAccountId);
        writer.Write("session");
        writer.Write("e7-local-session");
        writer.Write("additional");
        writer.WriteMapHeader(0);
        writer.Write("account_data");
        writer.WriteMapHeader(fields.Length);

        foreach (var field in fields)
        {
            writer.Write(field.Name);
            switch (field.Name)
            {
                case "id":
                case "user_number":
                    writer.Write(LocalAccountId);
                    break;
                case "name":
                    writer.Write("E7Local");
                    break;
                case "last_device_uid":
                    writer.Write(string.Empty);
                    break;
                case "session":
                    writer.Write("e7-local-session");
                    break;
                case "level":
                    writer.Write(1);
                    break;
                case "main_unit":
                    writer.Write(LocalHeroInstanceId);
                    break;
                case "unit_count":
                    writer.Write(1);
                    break;
                case "unit_inven":
                    writer.Write(50);
                    break;
                case "max_team":
                    writer.Write(2);
                    break;
                case "max_table":
                    writer.Write(8);
                    break;
                case "last_login_day_id":
                    writer.Write(dayId);
                    break;
                case "server_time":
                    WriteServerTime(ref writer, now, serverDay, dayId);
                    break;
                case "teams":
                    WriteLocalTeams(ref writer);
                    break;
                case "tutorial_list":
                    // This fixture represents a character that has already reached the lobby.
                    writer.WriteMapHeader(1);
                    writer.Write("init");
                    writer.Write(7);
                    break;
                case "units":
                    WriteLocalUnits(ref writer);
                    break;
                default:
                    WriteJsonValue(ref writer, field.Value);
                    break;
            }
        }

        writer.Flush();
        return output.WrittenSpan.ToArray();
    }

    internal static byte[] BuildProfileResponse()
    {
        using var defaults = JsonDocument.Parse(File.ReadAllBytes(ResourcePath("stove-character-response-build28.json")));
        var fields = defaults.RootElement.EnumerateObject().ToArray();
        var output = new ArrayBufferWriter<byte>();
        var writer = new MessagePackWriter(output);

        writer.WriteMapHeader(3);
        writer.Write("res");
        writer.Write("ok");
        writer.Write("server_time");
        writer.Write(DateTimeOffset.UtcNow.ToUnixTimeSeconds());
        writer.Write("response");
        writer.WriteMapHeader(fields.Length);

        foreach (var field in fields)
        {
            writer.Write(field.Name);
            switch (field.Name)
            {
                case "return_code":
                    writer.Write(0);
                    break;
                case "character_info_list":
                    WriteLocalCharacterInfoList(ref writer, field.Value);
                    break;
                case "id":
                    writer.Write(LocalAccountId);
                    break;
                case "password":
                    writer.Write("local-preflight");
                    break;
                case "world_id":
                    writer.Write("world_eu");
                    break;
                case "nickname_no":
                    writer.Write(LocalCharacterNumber);
                    break;
                default:
                    WriteJsonValue(ref writer, field.Value);
                    break;
            }
        }

        writer.Flush();
        return output.WrittenSpan.ToArray();
    }

    internal static byte[] BuildLobbyUpdate()
    {
        using var defaults = JsonDocument.Parse(File.ReadAllBytes(ResourcePath("stove-lobby-update-build28.json")));
        var fields = defaults.RootElement.EnumerateObject().ToArray();
        var output = new ArrayBufferWriter<byte>();
        var writer = new MessagePackWriter(output);
        writer.WriteMapHeader(fields.Length);
        foreach (var field in fields)
        {
            writer.Write(field.Name);
            if (field.Name == "res")
                writer.Write("ok");
            else if (field.Name == "teams")
                WriteLocalTeams(ref writer);
            else
                WriteJsonValue(ref writer, field.Value);
        }
        writer.Flush();
        return output.WrittenSpan.ToArray();
    }

    internal static byte[] BuildSimpleSuccess()
    {
        var output = new ArrayBufferWriter<byte>();
        var writer = new MessagePackWriter(output);
        writer.WriteMapHeader(1);
        writer.Write("res");
        writer.Write("ok");
        writer.Flush();
        return output.WrittenSpan.ToArray();
    }

    internal static byte[] BuildGrowthIndexSuccess()
    {
        var output = new ArrayBufferWriter<byte>();
        var writer = new MessagePackWriter(output);
        writer.WriteMapHeader(2);
        writer.Write("res");
        writer.Write("ok");
        writer.Write("reward_info");
        writer.WriteMapHeader(2);
        writer.Write("claimed_reward_count");
        writer.Write(0);
        writer.Write("high_score");
        writer.Write(0);
        writer.Flush();
        return output.WrittenSpan.ToArray();
    }

    internal static byte[] BuildContentsSuccess(string caller)
    {
        var output = new ArrayBufferWriter<byte>();
        var writer = new MessagePackWriter(output);
        writer.WriteMapHeader(5);
        writer.Write("res");
        writer.Write("ok");
        writer.Write("attributes");
        writer.WriteMapHeader(0);
        writer.Write("backtype");
        writer.WriteNil();
        writer.Write("caller");
        writer.Write(caller);
        writer.Write("open_schedules");
        writer.WriteMapHeader(0);
        writer.Flush();
        return output.WrittenSpan.ToArray();
    }

    internal static byte[] BuildMarketEpisodeSuccess(string tab)
    {
        var output = new ArrayBufferWriter<byte>();
        var writer = new MessagePackWriter(output);
        writer.WriteMapHeader(3);
        writer.Write("res");
        writer.Write("ok");
        writer.Write("tab");
        writer.Write(tab);
        writer.Write("list");
        writer.WriteArrayHeader(0);
        writer.Flush();
        return output.WrittenSpan.ToArray();
    }

    internal static byte[] BuildConditionUpdateSuccess()
    {
        var output = new ArrayBufferWriter<byte>();
        var writer = new MessagePackWriter(output);
        writer.WriteMapHeader(3);
        writer.Write("res");
        writer.Write("ok");
        writer.Write("additional_rtn");
        writer.WriteMapHeader(1);
        writer.Write("quest_m_id");
        writer.WriteNil();
        writer.Write("conditions");
        writer.WriteMapHeader(3);
        writer.Write("clear_conditions");
        writer.WriteArrayHeader(0);
        writer.Write("rewards");
        writer.WriteMapHeader(0);
        writer.Write("update_conditions");
        writer.WriteArrayHeader(0);
        writer.Flush();
        return output.WrittenSpan.ToArray();
    }

    private static string ResourcePath(string fileName) => Path.Combine(AppContext.BaseDirectory, "Resources", fileName);

    private static void WriteLocalCharacterInfoList(ref MessagePackWriter writer, JsonElement defaults)
    {
        if (defaults.ValueKind != JsonValueKind.Array || defaults.GetArrayLength() == 0)
            throw new InvalidDataException("The observed character profile template must contain one map entry.");

        var fields = defaults[0].EnumerateObject().ToArray();
        writer.WriteArrayHeader(1);
        writer.WriteMapHeader(fields.Length);
        foreach (var field in fields)
        {
            writer.Write(field.Name);
            switch (field.Name)
            {
                case "nickname":
                    writer.Write("E7Local");
                    break;
                case "nickname_no":
                    writer.Write(LocalCharacterNumber);
                    break;
                case "world_id":
                    writer.Write("world_eu");
                    break;
                default:
                    WriteJsonValue(ref writer, field.Value);
                    break;
            }
        }
    }

    private static void WriteServerTime(ref MessagePackWriter writer, DateTimeOffset now, DateTime serverDay, int dayId)
    {
        var monthStart = new DateTimeOffset(serverDay.Year, serverDay.Month, 1, ServerBoundaryHour, 0, 0, TimeSpan.Zero);
        int daysSinceThursday = (7 + (int)serverDay.DayOfWeek - (int)DayOfWeek.Thursday) % 7;
        var reset = new DateTimeOffset(serverDay.AddHours(ServerBoundaryHour), TimeSpan.Zero);
        var thursdayReset = reset.AddDays(-daysSinceThursday);

        writer.WriteMapHeader(7);
        writer.Write("login_time_now");
        writer.Write(now.ToUnixTimeSeconds());
        writer.Write("primal_time");
        writer.Write(PrimalTime.ToUnixTimeSeconds());
        writer.Write("server_boundary_hour");
        writer.Write(ServerBoundaryHour);
        writer.Write("server_time_zone");
        writer.Write("+00:00");
        writer.Write("server_time_month");
        writer.WriteMapHeader(2);
        writer.Write("start_time");
        writer.Write(monthStart.ToUnixTimeSeconds());
        writer.Write("end_time");
        writer.Write(monthStart.AddMonths(1).ToUnixTimeSeconds() - 1);
        writer.Write("today_day_id");
        writer.Write(dayId);
        writer.Write("this_week_thursday12kst");
        writer.Write(thursdayReset.ToUnixTimeSeconds());
    }

    private static void WriteLocalTeams(ref MessagePackWriter writer)
    {
        // The one-unit reference account carries its unit in team 12.
        writer.WriteMapHeader(1);
        writer.Write("12");
        writer.WriteArrayHeader(2);
        writer.WriteArrayHeader(1);
        writer.Write(LocalHeroInstanceId);
        writer.Write(0);
    }

    private static void WriteLocalUnits(ref MessagePackWriter writer)
    {
        writer.WriteMapHeader(1);
        writer.Write(LocalHeroInstanceId.ToString(System.Globalization.CultureInfo.InvariantCulture));
        writer.WriteMapHeader(11);
        writer.Write("id");
        writer.Write(LocalHeroInstanceId);
        writer.Write("code");
        writer.Write("c2007");
        writer.Write("ct");
        writer.Write(DateTimeOffset.UtcNow.ToUnixTimeSeconds());
        writer.Write("exp");
        writer.Write(1_384_450);
        writer.Write("f");
        writer.Write(0);
        writer.Write("g");
        writer.Write(6);
        writer.Write("l");
        writer.Write(true);
        writer.Write("opt");
        writer.Write(100001);
        writer.Write("s");
        writer.WriteArrayHeader(3);
        writer.Write(6);
        writer.Write(3);
        writer.Write(6);
        writer.Write("st");
        writer.Write(0);
        writer.Write("z");
        writer.Write(6);
    }

    private static void WriteJsonValue(ref MessagePackWriter writer, JsonElement value)
    {
        switch (value.ValueKind)
        {
            case JsonValueKind.Object:
                var properties = value.EnumerateObject().ToArray();
                writer.WriteMapHeader(properties.Length);
                foreach (var property in properties)
                {
                    writer.Write(property.Name);
                    WriteJsonValue(ref writer, property.Value);
                }
                break;
            case JsonValueKind.Array:
                var elements = value.EnumerateArray().ToArray();
                writer.WriteArrayHeader(elements.Length);
                foreach (var element in elements)
                    WriteJsonValue(ref writer, element);
                break;
            case JsonValueKind.String:
                writer.Write(value.GetString());
                break;
            case JsonValueKind.Number:
                if (value.TryGetInt64(out long integer))
                    writer.Write(integer);
                else
                    writer.Write(value.GetDouble());
                break;
            case JsonValueKind.True:
                writer.Write(true);
                break;
            case JsonValueKind.False:
                writer.Write(false);
                break;
            case JsonValueKind.Null:
                writer.WriteNil();
                break;
            default:
                throw new InvalidDataException($"Unsupported JSON default: {value.ValueKind}.");
        }
    }
}
