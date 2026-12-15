const { it } = require('node:test');
const assert = require('node:assert/strict');
const { readSnapshot } = require('../build/Release/IrSdkNodeBindings.node');
const JsIrSdk = require('../src/JsIrSdk');
const stub = require('./IrsdkNodeWrapper-stub');

// SDK v2 header followed by 144-byte variable descriptors, YAML and two rows.
// The newer row comes first, so choosing the final buffer would be wrong.
function snapshot(count = 96) {
  const fields = [
    ['Marker', 0, 0, 1],
    ['SessionTime', 5, 1, 1],
    ['PlayerIncidents', 2, 9, 1, 'irsdk_IncidentFlags'],
    ['CarIdxPaceFlags', 3, 13, count, 'irsdk_PaceFlags'],
    ['IsOnTrack', 1, 13 + 4 * count, 1],
    ['Speed', 4, 14 + 4 * count, 1],
    ['SessionFlags', 3, 18 + 4 * count, 1, 'irsdk_Flags'],
    ['SessionState', 2, 22 + 4 * count, 1, 'irsdk_SessionState'],
  ];
  const yaml = Buffer.from(
    'WeekendInfo:\r\n  Encoding: UTF8\r\n  Locale: "en-US"\r\n  AltAssetTag: "IMSA"\r\n' +
      'DriverInfo:\r\n  Drivers:\r\n    - TeamName: "Čaj: 東京 #7"\r\n'
  );
  const sessionOffset = 112 + 144 * fields.length;
  const row = sessionOffset + yaml.length;
  const size = 26 + 4 * count;
  const bytes = Buffer.alloc(row + size * 2 + 1).subarray(1);
  const header = [
    2,
    3,
    60,
    0,
    yaml.length,
    sessionOffset,
    fields.length,
    112,
    2,
    size,
    0,
    0,
    5,
    row,
    0,
    0,
    4,
    row + size,
  ];
  header.forEach((value, i) => bytes.writeInt32LE(value, i * 4));
  fields.forEach(([name, type, offset, length, unit = ''], i) => {
    const start = 112 + 144 * i;
    bytes.writeInt32LE(type, start);
    bytes.writeInt32LE(offset, start + 4);
    bytes.writeInt32LE(length, start + 8);
    bytes.write(name, start + 16);
    bytes.write(unit, start + 112);
  });
  yaml.copy(bytes, sessionOffset);
  bytes.write('A', row);
  bytes.writeDoubleLE(12.75, row + 1);
  bytes.writeInt32LE(0x0308, row + 9);
  bytes.writeInt32LE(6, row + 13 + 4 * (count - 1));
  bytes[row + 13 + 4 * count] = 1;
  bytes.writeFloatLE(41.5, row + 14 + 4 * count);
  bytes.writeUInt32LE(0x80000004, row + 18 + 4 * count);
  bytes.writeInt32LE(999, row + 22 + 4 * count);
  return bytes;
}

for (const count of [64, 72, 96]) {
  it(`decodes a packed native frame for ${count} cars and a UTF-8 session`, (t) => {
    const { values, description, sessionInfo } = readSnapshot(snapshot(count));
    assert.equal(description.CarIdxPaceFlags.count, count);
    assert.equal(values.CarIdxPaceFlags.length, count);
    assert.deepEqual(values.CarIdxPaceFlags.at(-1), [
      'PaceFlagsFreePass',
      'PaceFlagsWavedAround',
    ]);
    assert.deepEqual(values.SessionFlags, ['Green', 'StartGo']);
    assert.equal(values.Marker, 'A');
    assert.equal(values.IsOnTrack, true);
    assert.equal(values.Speed, 41.5);
    assert.equal(values.SessionTime, 12.75);
    assert.equal(values.SessionState, 999);
    assert.equal(values.PlayerIncidents, 'CarContact(2x)');

    t.mock.timers.enable();
    const sdk = new JsIrSdk(
      {
        ...stub,
        isConnected: () => true,
        updateTelemetry: () => true,
        getTelemetry: () => values,
        getTelemetryDescription: () => description,
        updateSessionInfo: () => true,
        getSessionInfo: () => sessionInfo,
      },
      { telemetryUpdateInterval: 1, sessionInfoUpdateInterval: 1 }
    );
    t.mock.timers.tick(1);
    assert.equal(
      sdk.sessionInfo.data.DriverInfo.Drivers[0].TeamName,
      'Čaj: 東京 #7'
    );
    assert.equal(sdk.sessionInfo.data.WeekendInfo.Locale, 'en-US');
    assert.equal(sdk.telemetry.values, values);
    sdk.stop();
  });
}

it('rejects truncated and inconsistent snapshot metadata', () => {
  assert.throws(() => readSnapshot(Buffer.alloc(12)), RangeError);
  for (const [offset, value] of [
    [16, -1],
    [20, 0x7fffffff],
    [24, 0x7fffffff],
    [28, -1],
    [32, 0],
    [32, 5],
    [36, -1],
    [52, 0x7fffffff],
    [112, 6],
    [116, -1],
    [120, 0x7fffffff],
  ]) {
    const bytes = snapshot();
    bytes.writeInt32LE(value, offset);
    assert.throws(() => readSnapshot(bytes), RangeError, `offset ${offset}`);
  }
});
