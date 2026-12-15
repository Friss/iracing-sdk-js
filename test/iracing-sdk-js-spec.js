const { it } = require('node:test');
const assert = require('node:assert/strict');
const sdk = require('..');

it('keeps one initialized instance until stop and allows restarting', (t) => {
  const first = sdk.init({ telemetryUpdateInterval: 25 });
  t.after(() => first.stop());
  assert.equal(sdk.init(), first);
  assert.equal(sdk.getInstance(), first);
  first.stop();
  first.stop();
  assert.equal(first.connected, false);
  const second = sdk.getInstance();
  t.after(() => second.stop());
  assert.notEqual(second, first);
  assert.equal(sdk.getInstance(), second);
});
