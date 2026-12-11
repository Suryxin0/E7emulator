using System.Net;
using System.Text.Json;
using E7.Server;
using E7.Server.Gateway;
using Microsoft.Data.Sqlite;

if (args.Length == 2 && args[0] is ("--stove-probe" or "--stove-preflight" or
    "--stove-character-preflight" or "--stove-profile-preflight" or "--stove-login-preflight"))
{
    using var shutdown = new CancellationTokenSource();
    Console.CancelKeyPress += (_, signal) =>
    {
        signal.Cancel = true;
        shutdown.Cancel();
    };
    var responseMode = args[0] switch
    {
        "--stove-probe" => StoveProbe.ResponseMode.Diagnostic,
        "--stove-preflight" => StoveProbe.ResponseMode.MissingWorldId,
        "--stove-character-preflight" => StoveProbe.ResponseMode.MissingCharacterNumber,
        "--stove-profile-preflight" => StoveProbe.ResponseMode.ProfileSetter,
        _ => StoveProbe.ResponseMode.LoginChain
    };
    await StoveProbe.RunAsync(TcpRequestCodec.FromClientExecutable(args[1]),
        responseMode, shutdown.Token);
    return;
}

var builder = WebApplication.CreateSlimBuilder(new WebApplicationOptions { Args = args, ContentRootPath = AppContext.BaseDirectory });
var config = builder.Configuration;
var profile = config["profile"] ?? "legacy";
if (profile is not ("legacy" or "main"))
    throw new ArgumentException("Choose --profile legacy or main.");
var catalogPath = config["catalog"] ?? Path.Combine(AppContext.BaseDirectory, "hero-catalog.json");
var saveName = profile == "main" ? "main-account.sqlite" : "hero-account.sqlite";
var savePath = config["save"] ?? Path.Combine(AppContext.BaseDirectory, "saves", saveName);
var catalog = JsonSerializer.Deserialize<HeroCatalog>(File.ReadAllBytes(catalogPath), HeroCatalog.Json)
    ?? throw new InvalidDataException($"Empty hero catalog: {catalogPath}");
var samples = Directory.GetFiles(Path.Combine(AppContext.BaseDirectory, "samples", profile), "*.json")
    .Order(StringComparer.Ordinal)
    .Select(path => JsonSerializer.Deserialize<HeroSeed>(File.ReadAllBytes(path), HeroCatalog.Json)
        ?? throw new InvalidDataException($"Empty hero sample: {path}"))
    .ToArray();
if (samples.Length == 0 || samples.Any(s => !catalog.Heroes.ContainsKey(s.HeroId)))
    throw new InvalidDataException($"Missing hero samples or definitions for {profile}.");
var save = new HeroSave(savePath, profile, samples);
var traceRoster = config.GetValue("trace-roster", false);

builder.WebHost.ConfigureKestrel(options => options.Listen(IPAddress.Loopback, config.GetValue("port", 8765)));
builder.Logging.ClearProviders();
builder.Logging.AddSimpleConsole(options => options.SingleLine = true);
builder.Logging.AddFilter(null, LogLevel.Warning);
builder.Services.Configure<Microsoft.Extensions.Logging.Console.ConsoleLoggerOptions>(
    options => options.LogToStandardErrorThreshold = LogLevel.Warning);
builder.Services.ConfigureHttpJsonOptions(options => options.SerializerOptions.PropertyNamingPolicy = JsonNamingPolicy.SnakeCaseLower);
var app = builder.Build();
app.Use(async (context, next) =>
{
    context.Response.Headers.CacheControl = "no-store";
    try { await next(); }
    catch (Exception ex) when (ex is AmbiguousHeroException or KeyNotFoundException or ArgumentOutOfRangeException
        or InvalidDataException or SqliteException)
    {
        var (status, error) = ex switch
        {
            AmbiguousHeroException => (409, "Multiple owned copies. Select an instance ID from /account/units."),
            KeyNotFoundException => (404, "Unknown hero."),
            ArgumentOutOfRangeException => (400, "Level must be positive and within the known level cap."),
            _ => (500, "Could not read or update the local save.")
        };
        if (status == 500) app.Logger.LogError(ex, "Hero save request failed");
        context.Response.StatusCode = status;
        await context.Response.WriteAsJsonAsync(new { error });
    }
});
if (config["pc-module-config"] is string moduleConfigPath)
{
    var moduleConfig = File.ReadAllBytes(moduleConfigPath);
    app.MapGet("/live/application_no/STATIC/pcsdk/pcClientModuleConfig/ServerDefaultConfig_0.0.0.json",
        () => Results.Bytes(moduleConfig, "application/json"));
}
app.MapGet("/account/units", async (HttpContext context) =>
{
    var receivedAt = DateTimeOffset.UtcNow;
    var roster = new { catalog.ResourceBuild, units = save.Roster().Select(catalog.Unit).ToArray() };
    if (traceRoster)
        context.Response.Headers["X-Request-Id"] = context.TraceIdentifier;
    await context.Response.WriteAsJsonAsync(roster, context.RequestAborted);
    if (traceRoster)
        Console.Error.WriteLine(JsonSerializer.Serialize(new
        {
            Event = "roster_response", RequestId = context.TraceIdentifier, ReceivedAt = receivedAt,
            WrittenAt = DateTimeOffset.UtcNow, context.Request.Method, Path = context.Request.Path.Value,
            PeerPort = context.Connection.RemotePort, Status = context.Response.StatusCode, Response = roster
        }, HeroCatalog.Json));
});
app.MapGet("/heroes", () => new { catalog.ResourceBuild, heroes = save.Roster().Select(catalog.Detail).ToArray() });
app.MapGet("/account/units/{id:long}", (long id) => save.GetOrSetLevel(id, null, null, catalog.Unit));
app.MapGet("/heroes/{code}", (string code) => save.GetOrSetLevel(null, code, null, catalog.Detail));
app.MapPut("/account/units/{id:long}/level", (long id, JsonElement body) => Update(id, null, body, catalog.Unit));
app.MapPut("/heroes/{code}/level", (string code, JsonElement body) => Update(null, code, body, catalog.Detail));

IResult Update(long? id, string? code, JsonElement body, Func<OwnedHero, object> render)
{
    if (body.ValueKind != JsonValueKind.Object || body.EnumerateObject().Count() != 1 ||
        !body.TryGetProperty("level", out var level) || level.ValueKind != JsonValueKind.Number || !level.TryGetInt64(out var value))
        return Results.BadRequest(new { error = "Expected a JSON object containing an integer level." });
    return Results.Ok(save.GetOrSetLevel(id, code, value, render));
}

await app.StartAsync();
Console.WriteLine(app.Urls.Single());
await app.WaitForShutdownAsync();
