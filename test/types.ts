import sdk = require('..');
import { init, type TelemetryDescription, type IncidentType } from '..';

const racing = init({ telemetryUpdateInterval: 16 });
racing.on('Telemetry', ({ values }) => {
  const incident: IncidentType | number = values.PlayerIncidents;
  const flags: sdk.PaceFlag[] = values.CarIdxPaceFlags[71];
  const state: sdk.SessionState | number = values.SessionState;
  const surfaces: (sdk.TrackSurface | number)[] = values.CarIdxTrackSurface;
  // @ts-expect-error Unrecognized enum values pass through as numbers.
  const known: sdk.SessionState = values.SessionState;
  // @ts-expect-error Vehicle-specific channels are not guaranteed.
  const abs: number = values.dcABS;
  console.log(incident, flags, state, surfaces, known, abs);
});
racing.on('update', (event) => {
  if (event.type === 'TelemetryDescription') {
    const variables: TelemetryDescription = event.data;
    console.log(variables.CarIdxLap?.count);
  }
  if (event.type === 'SessionInfo') {
    const results = event.data.SessionInfo.Sessions[0].ResultsPositions;
    const laps: number | undefined = results?.[0].LapsComplete;
    console.log(laps);
  }
});
racing.execPitCmd(racing.Consts.PitCommand.TC, 1);
racing.emit('Connected');
// @ts-expect-error Telemetry requires a timestamp and values.
racing.emit('Telemetry', { data: 'bad' });
// @ts-expect-error Event names are case-sensitive.
racing.on('telemetry', () => {});
// @ts-expect-error SessionInfo has no telemetry values.
racing.once('SessionInfo', (event) => event.values);
racing.stop();

const custom = sdk.init({ sessionInfoParser: (yaml) => ({ raw: yaml }) });
custom.once('SessionInfo', ({ data }) => data.raw.toUpperCase());
custom.addListener('update', (event) => {
  if (event.type === 'SessionInfo') event.data.raw.toLowerCase();
});
// @ts-expect-error The custom parser does not produce a WeekendInfo property.
custom.sessionInfo?.data.WeekendInfo;
sdk.getInstance<{ raw: string }>().sessionInfo?.data.raw.toUpperCase();
custom.stop();
