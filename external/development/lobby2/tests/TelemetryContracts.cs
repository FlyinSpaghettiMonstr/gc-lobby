#:project ../integrations/Contracts/Lobby2.Contracts.csproj
#:property PublishAot=false

// Run with dotnet run --file external/development/lobby2/tests/TelemetryContracts.cs
using System.Text.Json;
using System.Text.RegularExpressions;
using System.Buffers.Binary;

static byte[] Batch(int schemaVersion, params (string type, object data)[] events) =>
    JsonSerializer.SerializeToUtf8Bytes(new
    {
        kind = "telemetry", schemaVersion, missionId = Guid.NewGuid(), recordingId = Guid.NewGuid(),
        revision = 0, startedAt = 1, world = "test", gameVersion = "test", assetManifestId = "test",
        clock = "session-world-ms", coordinates = "enfusion-world-metres", sampleHz = 5,
        firstSequence = 1, fromMs = 0, untilMs = events.Length * 200,
        closed = false, stopReason = "", droppedRecords = 0,
        coverage = new
        {
            actors = "players-and-ai", pose = schemaVersion == 2 ? "inferred" : "state",
            shots = true, impacts = true, damage = true, grenades = true, vehicles = true, gear = true
        },
        records = events.Select((e, i) => new { sequence = i + 1, timeMs = i * 200, e.type, e.data })
    });

static void Reject(string test, byte[] bytes, string? expectedRule = null)
{
    try { using var batch = LobbyBatch.Read(bytes); }
    catch (Exception error) when (LobbyBatch.IsInvalid(error))
    {
        if (expectedRule != null && TelemetryContract.FailureRule(error) != expectedRule)
            throw new Exception($"Wrong validation rule for {test}.");
        return;
    }
    throw new Exception($"Accepted invalid telemetry: {test}");
}

const string vehicle = "entity-1";
int[] zero = [0, 0, 0];
var spawn = new Dictionary<string, object>
{
    ["entity"] = vehicle, ["kind"] = "vehicle", ["prefab"] = "vehicle.et", ["faction"] = "TEST",
    ["playerIdentity"] = "", ["position"] = zero, ["anglesDegrees"] = zero
};
using var legacy = LobbyBatch.Read(Batch(2, ("spawn", spawn)));

// One engine transition used to reject the entire batch, including other players' movement.
spawn["engineOn"] = false;
var start = new { entity = vehicle, engineOn = true };
var stop = new { entity = vehicle, engineOn = false };
var playerState = new
{
    entity = "entity-2", position = new[] { 30, 2, 18 }, anglesDegrees = zero, velocity = new[] { 3, 0, 0 },
    previousSampleMs = 200, discontinuity = false, aimRadians = zero, lookRadians = zero,
    stance = 0, flags = 0, command = 1, lean = 0, dynamicStance = 1, movement = 1
};
using var original = LobbyBatch.Read(Batch(2, ("spawn", spawn), ("engine-state", start),
    ("state", playerState), ("engine-state", stop)));
var wire = TelemetryBinary.Encode(original.Root);
using var decoded = LobbyBatch.Read(wire);
if (!decoded.Binary || !JsonElement.DeepEquals(original.Root, decoded.Root))
    throw new Exception("L2TB changed engine events, movement, timestamps or sequence order.");

// This fixture has one character row and no vehicle rows. Its last float is
// the native movement animation sample. The preceding float is dynamic stance.
foreach (var (sample, expected) in new[] { (4.75f, 3), (3f, 3), (-0.25f, 0), (0f, 0) })
{
    BinaryPrimitives.WriteSingleLittleEndian(wire.AsSpan(^4), sample);
    using var bounded = LobbyBatch.Read(wire);
    var expectedRow = playerState with { movement = expected };
    var rows = bounded.Root.GetProperty("records");
    var prior = original.Root.GetProperty("records");
    if (rows.GetArrayLength() != 4 || !JsonElement.DeepEquals(rows[2].GetProperty("data"), JsonSerializer.SerializeToElement(expectedRow))
        || rows[2].GetProperty("timeMs").GetInt32() != 400 || rows[2].GetProperty("sequence").GetInt32() != 3
        || !JsonElement.DeepEquals(rows[0], prior[0]) || !JsonElement.DeepEquals(rows[1], prior[1]) || !JsonElement.DeepEquals(rows[3], prior[3])
        || BinaryPrimitives.ReadSingleLittleEndian(wire.AsSpan(^4)) != sample)
        throw new Exception("Movement normalization changed the recording or another field.");
}
BinaryPrimitives.WriteSingleLittleEndian(wire.AsSpan(^4), float.NaN);
Reject("nonfinite movement", wire);
BinaryPrimitives.WriteSingleLittleEndian(wire.AsSpan(^4), 5f);
BinaryPrimitives.WriteSingleLittleEndian(wire.AsSpan(^8), 2f);
Reject("out-of-range dynamic stance", wire, "dynamicStance_high_within_unit");

Reject("missing engineOn", Batch(2, ("engine-state", new { entity = vehicle })));
Reject("nonboolean engineOn", Batch(2, ("engine-state", new { entity = vehicle, engineOn = 1 })));
Reject("missing entity", Batch(2, ("engine-state", new { engineOn = true })));
Reject("empty entity", Batch(2, ("engine-state", new { entity = "", engineOn = true })));
Reject("schema 1 transition", Batch(1, ("engine-state", start)));
Reject("unknown event", Batch(2, ("unknown-event", start)), "unknown_event");
Reject("invalid state", Batch(2, ("state", playerState with { movement = 80, previousSampleMs = 0 })), "movement_high_large");
Reject("invalid status", Batch(2, ("character-status", new { entity = vehicle, status = "private" })), "character_status");
spawn["engineOn"] = "false";
Reject("nonboolean initial state", Batch(2, ("spawn", spawn)));

// Guard the Enforce event names too. Voice and shots are passed through a variable,
// and the two numeric row types are implicit in the L2TB tables.
var emitted = new HashSet<string> { "state", "vehicle-state" };
foreach (var path in Directory.EnumerateFiles("scripts/Game/Stats", "*.c"))
{
    var source = File.ReadAllText(path);
    foreach (Match match in Regex.Matches(source, @"(?:BeginRecord|CommitSnapshot|RecordShot)\s*\(\s*""([^""]+)"""))
        emitted.Add(match.Groups[1].Value);
    foreach (Match match in Regex.Matches(source, @"\btype\s*=\s*""(voice-[^""]+)"""))
        emitted.Add(match.Groups[1].Value);
}
var validator = File.ReadAllText("external/development/lobby2/integrations/Contracts/TelemetryContract.cs");
foreach (var type in emitted)
    if (!validator.Contains($"case \"{type}\":", StringComparison.Ordinal))
        throw new Exception($"No decoder case for producer event '{type}'.");
Console.WriteLine($"Engine transitions and {emitted.Count} producer event names passed.");
