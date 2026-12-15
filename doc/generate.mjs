import { readFile, writeFile } from 'node:fs/promises';
import jsdoc from 'jsdoc-to-markdown';

// Finish rendering before replacing the README, so a failed build leaves it intact.
const markdown = await jsdoc.render({
  files: ['src/iracing-sdk-js.js', 'src/JsIrSdk.js', 'src/consts/IrSdkConsts.js'],
  template: await readFile('doc/README.hbs', 'utf8'),
  partial: ['doc/examples.hbs'],
  'heading-depth': 3,
  'module-index-format': 'none',
  'global-index-format': 'none',
  'no-cache': true,
  EOL: 'posix',
});

// Keep Markdown hard breaks without trailing whitespace.
const output = markdown
  .replace(/\r\n?/g, '\n')
  .replace(/(\S) {2,}\n(?=\*\*)/g, '$1<br>\n')
  .replace(/[ \t]+$/gm, '');
await writeFile('README.md', output.trimEnd() + '\n');
