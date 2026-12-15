const { execSync, execFileSync } = require('node:child_process');
const { existsSync, readFileSync } = require('node:fs');
const { dirname, join } = require('node:path');

// A global npm can shadow the copy shipped with Node on Windows. Older
// node-gyp releases import distutils, which Python 3.12 removed.
function needsBundledGyp() {
  const configured = process.env.npm_config_node_gyp;
  if (process.platform !== 'win32' || !configured) return false;

  const manifest = join(dirname(configured), '..', 'package.json');
  if (!existsSync(manifest)) return false;
  const { name, version } = JSON.parse(readFileSync(manifest, 'utf8'));
  return name === 'node-gyp' && Number.parseInt(version, 10) < 10;
}

const bundled = join(
  dirname(process.execPath),
  'node_modules/npm/node_modules/node-gyp/bin/node-gyp.js'
);
const options = { stdio: 'inherit' };
if (needsBundledGyp() && existsSync(bundled)) {
  execFileSync(process.execPath, [bundled, 'rebuild'], options);
} else {
  execSync('node-gyp rebuild', options);
}
