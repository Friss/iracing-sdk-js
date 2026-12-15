const { mkdirSync, writeFileSync } = require('node:fs');
const { join } = require('node:path');
const constants = require('../src/consts/IrSdkConsts');
const session = require('../sample-data/sessioninfo.json');
const telemetry = require('../sample-data/telemetry.json');
const descriptions = require('../sample-data/telemetry-desc.json');

// Generate literal assignments so tsc checks enum members and nested arrays.
// Importing JSON directly would widen string literals to string.
mkdirSync('build', { recursive: true });
const fixture = join('build', 'sample-types.ts');
const literal = (value) => JSON.stringify(value, null, 2);
writeFileSync(
  fixture,
  `
import type sdk = require('..');
type KnownChannels = {
  [K in keyof sdk.TelemetryValues as string extends K ? never : K]: sdk.TelemetryValues[K]
};
const values: KnownChannels = ${literal(telemetry.values)};
const descriptions: sdk.TelemetryDescription = ${literal(descriptions)};
const session: sdk.SessionInfoData = ${literal(session.data)};
const constants: sdk.IrSdkConsts = ${literal(constants)};
`
);
