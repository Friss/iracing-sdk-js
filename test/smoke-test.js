const assert = require('node:assert/strict');
const { once } = require('node:events');
const { it } = require('node:test');
const sdk = require('..');

const primitives = {
  bool: 'boolean',
  int: 'number',
  float: 'number',
  double: 'number',
  char: 'string',
};

function validateValue(value, { name, type, unit }) {
  if (type === 'bitField') {
    // A newer SDK can add units that we pass through as raw integers.
    if (Number.isInteger(value)) return;
    assert.ok(Array.isArray(value), name);
    for (const flag of value) assert.equal(typeof flag, 'string', name);
  } else if (type === 'int' && unit.startsWith('irsdk_')) {
    assert.ok(typeof value === 'string' || Number.isInteger(value), name);
  } else {
    assert.equal(typeof value, primitives[type], name);
    if (type === 'char') assert.equal(value.length, 1, name);
  }
}

it(
  'receives live telemetry, descriptions and session data',
  { timeout: 15000 },
  async (t) => {
    const iracing = sdk.init({ sessionInfoUpdateInterval: 100 });
    t.after(() => iracing.stop());
    t.diagnostic('Waiting for a loaded iRacing session or replay');
    const [, [description], [frame], [session]] = await Promise.all(
      ['Connected', 'TelemetryDescription', 'Telemetry', 'SessionInfo'].map(
        (event) => once(iracing, event)
      )
    );
    assert.ok(frame.timestamp instanceof Date);
    assert.ok(session.timestamp instanceof Date);
    assert.ok(session.data.WeekendInfo);
    assert.ok(Object.keys(description).length > 0);

    for (const [name, variable] of Object.entries(description)) {
      const value = frame.values[name];
      if (variable.count > 1) {
        assert.ok(Array.isArray(value), name);
        assert.equal(value.length, variable.count, name);
        for (const item of value) validateValue(item, variable);
      } else {
        validateValue(value, variable);
      }
    }
  }
);
