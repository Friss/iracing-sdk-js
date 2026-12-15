const { load } = require('js-yaml');

// Legacy sessions can contain unquoted team names with YAML punctuation.
// Only rewrite whole TeamName fields. Keep quoted UTF-8 session data intact.
const teamName = /^([ \t]*(?:-[ \t]+)?TeamName:[ \t]+)([^\r\n]+)$/gm;

function createSessionInfoParser() {
  return function parseSessionInfo(text) {
    const yaml = text.replace(teamName, (line, prefix, value) => {
      const name = value.trimEnd();
      if (
        (name.startsWith('"') && name.endsWith('"')) ||
        (name.startsWith("'") && name.endsWith("'"))
      ) {
        return line;
      }
      return prefix + "'" + name.replaceAll("'", "''") + "'";
    });
    return load(yaml);
  };
}

module.exports = createSessionInfoParser;
