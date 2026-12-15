const { once } = require('node:events');
const { writeFile } = require('node:fs/promises');
const sdk = require('..');

// Keep the shape of the SDK output without publishing account details.
function anonymize({ DriverInfo, WeekendInfo, RadioInfo }) {
  DriverInfo.DriverUserID = 0;
  DriverInfo.DriverSetupName = 'example';
  for (const [index, driver] of DriverInfo.Drivers.entries()) {
    Object.assign(driver, {
      UserName: `Driver ${index + 1}`,
      AbbrevName: null,
      Initials: null,
      UserID: index,
      TeamID: index,
      TeamName: `Team ${index + 1}`,
      IRating: 0,
      LicLevel: 0,
      LicSubLevel: 0,
      LicString: '',
      LicColor: '',
    });
  }
  WeekendInfo.SessionID = 0;
  WeekendInfo.SubSessionID = 0;
  WeekendInfo.TelemetryOptions.TelemetryDiskFile = '';
  for (const radio of RadioInfo.Radios) {
    for (const frequency of radio.Frequencies) {
      if (!frequency.FrequencyName.startsWith('@')) {
        frequency.FrequencyName = 'Example';
      }
    }
  }
}

async function main() {
  const iracing = sdk.init({
    telemetryUpdateInterval: 100,
    sessionInfoUpdateInterval: 100,
  });
  try {
    const signal = AbortSignal.timeout(15000);
    const [[description], [telemetry], [session]] = await Promise.all(
      ['TelemetryDescription', 'Telemetry', 'SessionInfo'].map((event) =>
        once(iracing, event, { signal })
      )
    );
    anonymize(session.data);
    telemetry.values.SessionUniqueID = 0;
    const samples = {
      'telemetry-desc': description,
      telemetry,
      sessioninfo: session,
    };
    for (const [name, sample] of Object.entries(samples)) {
      await writeFile(
        `sample-data/${name}.json`,
        JSON.stringify(sample, null, 2)
      );
    }
    console.log(
      `Wrote ${Object.keys(description).length} telemetry fields and session data.`
    );
  } finally {
    iracing.stop();
  }
}

main().catch((error) => {
  console.error(error);
  process.exitCode = 1;
});
