# iracing-sdk-js

(Another) Unofficial [iRacing](http://www.iracing.com/) SDK implementation for Node.js.

[![npm version](https://img.shields.io/npm/v/iracing-sdk-js.svg)](https://www.npmjs.com/package/iracing-sdk-js)

**iracing-sdk-js** provides data access (live telemetry and session info) and most of the available commands. You can find some usage examples in the [examples](https://github.com/friss/iracing-sdk-js/tree/main/examples) directory, and there are some [data samples](https://github.com/friss/iracing-sdk-js/tree/main/sample-data) too.

Tested with [iRacing 2027 Season 1](https://support.iracing.com/support/solutions/articles/31000180089-2027-season-1-initial-release-notes-2026-12-08-01-) (build `2026.12.08.01`) in a Windows Test Drive. The session reader accepts UTF-8 and falls back to Latin-1 for older data. Car arrays follow each variable's reported count. Use `values.CarIdxLap.length` or `telemetryDescription.CarIdxLap.count` instead of assuming 64 cars.

The native reader uses iRacing SDK 1.20's buffer index and tick counters to skip frames that the simulator is still writing. It also accepts older telemetry headers that leave these fields empty.

With `telemetryUpdateInterval` set to 0 (the default) or 1 ms, a delayed poll can emit several `Telemetry` events in order. Use `values.SessionTick` for simulation timing. The event timestamp records delivery time. Slow listeners can still miss frames once iRacing overwrites them. Intervals above 1 ms sample only the latest frame.

## Installing

Use x64 Node.js 22.9 or later. Installation compiles the Node-API addon locally. On Windows, install Python and the **Desktop development with C++** workload in Visual Studio 2022 or Build Tools, including a Windows SDK. See the [node-gyp setup instructions](https://github.com/nodejs/node-gyp#on-windows).

With Python 3.12, use an npm release that bundles node-gyp 10 or later. npm 10.9.2 works. If installation reports a missing `distutils` module, check whether an older global npm is ahead of Node's bundled npm on your PATH.

```sh
npm install iracing-sdk-js
```

Load a Test Drive or replay in iRacing and run this example to read one frame.

```js
const iracing = require('iracing-sdk-js').init({ telemetryUpdateInterval: 16 });
iracing.once('Telemetry', ({ values }) => {
  console.log(values.SessionTick, values.Speed, values.CarIdxLap.length);
  iracing.stop();
});
```

The SDK retries every 10 seconds while iRacing is unavailable. Disconnecting clears cached data. Call `stop()` to release the connection and stop retries. A subsequent `init()` creates a fresh instance.

## Migrating to 2.0

* The minimum Node version is 22.9. Reinstall the package to build the Node-API addon.
* Use the typed event names with their exact capitalization. A custom session parser determines the session type on the instance returned by `init()`. Keep that instance when using a custom parser.
* Check optional setup sections and vehicle-specific telemetry before reading them. Unknown integer enums remain numeric, so handle numbers alongside known string labels.
* Incident labels use the reported penalty when available. The loss-of-control label is now `OutOfControl`. Pace flags include `PaceFlagsWavedAround` and no longer duplicate `PaceFlagsFreePass`.
* A disconnect clears cached telemetry and session data before listeners run. Keep the preceding frame yourself if needed.

## API documentation

<a name="module_irsdk"></a>

### irsdk

* [irsdk](#module_irsdk)
    * [.init([opts])](#module_irsdk.init) ⇒ [<code>iracing</code>](#iracing)
    * [.getInstance()](#module_irsdk.getInstance) ⇒ [<code>iracing</code>](#iracing)

<a name="module_irsdk.init"></a>

#### irsdk.init([opts]) ⇒ [<code>iracing</code>](#iracing)
Initialize JsIrSdk, can be done once before using getInstance first time.

**Kind**: static method of [<code>irsdk</code>](#module_irsdk)<br>
**Returns**: [<code>iracing</code>](#iracing) - Running instance of JsIrSdk

| Param | Type | Default | Description |
| --- | --- | --- | --- |
| [opts] | <code>Object</code> |  | Options |
| [opts.telemetryUpdateInterval] | <code>Integer</code> | <code>0</code> | Telemetry update interval, milliseconds |
| [opts.sessionInfoUpdateInterval] | <code>Integer</code> | <code>0</code> | SessionInfo update interval, milliseconds |
| [opts.sessionInfoParser] | [<code>sessionInfoParser</code>](#iracing..sessionInfoParser) |  | Custom parser for session info |


```js
const irsdk = require('iracing-sdk-js')
// look for telemetry updates only once per 100 ms
const iracing = irsdk.init({telemetryUpdateInterval: 100})
```
<a name="module_irsdk.getInstance"></a>

#### irsdk.getInstance() ⇒ [<code>iracing</code>](#iracing)
Get initialized instance of JsIrSdk

**Kind**: static method of [<code>irsdk</code>](#module_irsdk)<br>
**Returns**: [<code>iracing</code>](#iracing) - Running instance of JsIrSdk

```js
const irsdk = require('iracing-sdk-js')
const iracing = irsdk.getInstance()
```
<a name="iracing"></a>

### iracing ⇐ <code>events.EventEmitter</code>
JsIrSdk is javascript implementation of iRacing SDK.

  Don't use constructor directly, use [getInstance](#module_irsdk.getInstance).

**Kind**: global class<br>
**Extends**: <code>events.EventEmitter</code><br>
**Emits**: [<code>Connected</code>](#iracing+event_Connected), [<code>Disconnected</code>](#iracing+event_Disconnected), [<code>Telemetry</code>](#iracing+event_Telemetry), [<code>TelemetryDescription</code>](#iracing+event_TelemetryDescription), [<code>SessionInfo</code>](#iracing+event_SessionInfo)<br>
**See**: [EventEmitter API](https://nodejs.org/api/events.html#events_class_eventemitter)

* [iracing](#iracing) ⇐ <code>events.EventEmitter</code>
    * [new JsIrSdk()](#new_iracing_new)
    * _instance_
        * [.telemetry](#iracing+telemetry)
        * [.telemetryDescription](#iracing+telemetryDescription)
        * [.sessionInfo](#iracing+sessionInfo)
        * [.Consts](#iracing+Consts) : [<code>IrSdkConsts</code>](#IrSdkConsts)
        * [.camControls](#iracing+camControls) : <code>Object</code>
        * [.playbackControls](#iracing+playbackControls) : <code>Object</code>
        * [.execCmd(msgId, [arg1], [arg2], [arg3])](#iracing+execCmd)
        * [.reloadTextures()](#iracing+reloadTextures)
        * [.reloadTexture(carIdx)](#iracing+reloadTexture)
        * [.execChatCmd(cmd, [arg])](#iracing+execChatCmd)
        * [.execChatMacro(num)](#iracing+execChatMacro)
        * [.execPitCmd(cmd, [arg])](#iracing+execPitCmd)
        * [.execTelemetryCmd(cmd)](#iracing+execTelemetryCmd)
        * [.stop()](#iracing+stop)
        * ["TelemetryDescription"](#iracing+event_TelemetryDescription)
        * ["Telemetry"](#iracing+event_Telemetry)
        * ["SessionInfo"](#iracing+event_SessionInfo)
        * ["update"](#iracing+event_update)
        * ["Connected"](#iracing+event_Connected)
        * ["Disconnected"](#iracing+event_Disconnected)
    * _inner_
        * [~sessionInfoParser](#iracing..sessionInfoParser) ⇒ <code>Object</code>

<a name="new_iracing_new"></a>

#### new JsIrSdk()

```js
const iracing = require('iracing-sdk-js').getInstance()
```
<a name="iracing+telemetry"></a>

#### iracing.telemetry
Most recent telemetry frame, or null while disconnected.

**Kind**: instance property of [<code>iracing</code>](#iracing)
<a name="iracing+telemetryDescription"></a>

#### iracing.telemetryDescription
Variable descriptions for the active session.

**Kind**: instance property of [<code>iracing</code>](#iracing)
<a name="iracing+sessionInfo"></a>

#### iracing.sessionInfo
Most recent parsed session, or null while disconnected.

**Kind**: instance property of [<code>iracing</code>](#iracing)
<a name="iracing+Consts"></a>

#### iracing.Consts : [<code>IrSdkConsts</code>](#IrSdkConsts)
iRacing SDK related constants

**Kind**: instance property of [<code>iracing</code>](#iracing)
<a name="iracing+camControls"></a>

#### iracing.camControls : <code>Object</code>
Camera controls

**Kind**: instance property of [<code>iracing</code>](#iracing)
<a name="iracing+playbackControls"></a>

#### iracing.playbackControls : <code>Object</code>
Replay and playback controls

**Kind**: instance property of [<code>iracing</code>](#iracing)
<a name="iracing+execCmd"></a>

#### iracing.execCmd(msgId, [arg1], [arg2], [arg3])
Execute any of available commands, excl. FFB command

**Kind**: instance method of [<code>iracing</code>](#iracing)

| Param | Type | Description |
| --- | --- | --- |
| msgId | <code>Integer</code> | Message id |
| [arg1] | <code>Integer</code> | 1st argument |
| [arg2] | <code>Integer</code> | 2nd argument |
| [arg3] | <code>Integer</code> | 3rd argument |

<a name="iracing+reloadTextures"></a>

#### iracing.reloadTextures()
Reload all car textures

**Kind**: instance method of [<code>iracing</code>](#iracing)

```js
iracing.reloadTextures() // reload all paints
```
<a name="iracing+reloadTexture"></a>

#### iracing.reloadTexture(carIdx)
Reload car's texture

**Kind**: instance method of [<code>iracing</code>](#iracing)

| Param | Type | Description |
| --- | --- | --- |
| carIdx | <code>Integer</code> | car to reload |


```js
iracing.reloadTexture(1) // reload paint of carIdx=1
```
<a name="iracing+execChatCmd"></a>

#### iracing.execChatCmd(cmd, [arg])
Execute chat command

**Kind**: instance method of [<code>iracing</code>](#iracing)

| Param | Type | Description |
| --- | --- | --- |
| cmd | [<code>ChatCommand</code>](#IrSdkConsts.ChatCommand) |  |
| [arg] | <code>Integer</code> | Command argument, if needed |


```js
iracing.execChatCmd('cancel') // close chat window
```
<a name="iracing+execChatMacro"></a>

#### iracing.execChatMacro(num)
Execute chat macro

**Kind**: instance method of [<code>iracing</code>](#iracing)

| Param | Type | Description |
| --- | --- | --- |
| num | <code>Integer</code> | Macro's number (0-15) |


```js
iracing.execChatMacro(1) // macro 1
```
<a name="iracing+execPitCmd"></a>

#### iracing.execPitCmd(cmd, [arg])
Execute pit command

**Kind**: instance method of [<code>iracing</code>](#iracing)

| Param | Type | Description |
| --- | --- | --- |
| cmd | [<code>PitCommand</code>](#IrSdkConsts.PitCommand) |  |
| [arg] | <code>Integer</code> | Command argument, if needed |


```js
// full tank, no tires, no tear off
iracing.execPitCmd('clear')
iracing.execPitCmd('fuel', 999) // 999 liters
iracing.execPitCmd('lf') // new left front
iracing.execPitCmd('lr', 200) // new left rear, 200 kPa
```
<a name="iracing+execTelemetryCmd"></a>

#### iracing.execTelemetryCmd(cmd)
Control telemetry logging (ibt file)

**Kind**: instance method of [<code>iracing</code>](#iracing)

| Param | Type | Description |
| --- | --- | --- |
| cmd | [<code>TelemCommand</code>](#IrSdkConsts.TelemCommand) | Command: start/stop/restart |


```js
iracing.execTelemetryCmd('restart')
```
<a name="iracing+stop"></a>

#### iracing.stop()
Stop polling and release shared memory. Call init() to start again.

**Kind**: instance method of [<code>iracing</code>](#iracing)
<a name="iracing+event_TelemetryDescription"></a>

#### "TelemetryDescription"
Descriptions of the available telemetry variables

**Kind**: event emitted by [<code>iracing</code>](#iracing)
<a name="iracing+event_Telemetry"></a>

#### "Telemetry"
Telemetry update

**Kind**: event emitted by [<code>iracing</code>](#iracing)

```js
iracing.on('Telemetry', evt => console.log(evt.values.RPM))
```
<a name="iracing+event_SessionInfo"></a>

#### "SessionInfo"
Parsed session update

**Kind**: event emitted by [<code>iracing</code>](#iracing)

```js
iracing.on('SessionInfo', evt => console.log(evt.data))
```
<a name="iracing+event_update"></a>

#### "update"
any update event

**Kind**: event emitted by [<code>iracing</code>](#iracing)

```js
iracing.on('update', function (evt) {
  console.log(evt)
})
```
<a name="iracing+event_Connected"></a>

#### "Connected"
iRacing, sim, is started

**Kind**: event emitted by [<code>iracing</code>](#iracing)

```js
iracing.on('Connected', function (evt) {
  console.log(evt)
})
```
<a name="iracing+event_Disconnected"></a>

#### "Disconnected"
iRacing, sim, was closed

**Kind**: event emitted by [<code>iracing</code>](#iracing)

```js
iracing.on('Disconnected', function (evt) {
  console.log(evt)
})
```
<a name="iracing..sessionInfoParser"></a>

#### iracing~sessionInfoParser ⇒ <code>Object</code>
Parser for SessionInfo YAML

**Kind**: inner typedef of [<code>iracing</code>](#iracing)<br>
**Returns**: <code>Object</code> - parsed session info

| Param | Type | Description |
| --- | --- | --- |
| sessionInfo | <code>String</code> | SessionInfo YAML |

<a name="IrSdkConsts"></a>

### IrSdkConsts
IrSdkConsts, iRacing SDK constants/enums.

**Kind**: global constant

```js
const IrSdkConsts = require('iracing-sdk-js').getInstance().Consts
```

* [IrSdkConsts](#IrSdkConsts)
    * [.BroadcastMsg](#IrSdkConsts.BroadcastMsg)
    * [.CameraState](#IrSdkConsts.CameraState)
    * [.RpyPosMode](#IrSdkConsts.RpyPosMode)
    * [.RpySrchMode](#IrSdkConsts.RpySrchMode)
    * [.RpyStateMode](#IrSdkConsts.RpyStateMode)
    * [.ReloadTexturesMode](#IrSdkConsts.ReloadTexturesMode)
    * [.ChatCommand](#IrSdkConsts.ChatCommand)
    * [.PitCommand](#IrSdkConsts.PitCommand)
    * [.VideoCaptureMode](#IrSdkConsts.VideoCaptureMode)
    * [.TelemCommand](#IrSdkConsts.TelemCommand)
    * [.CamFocusAt](#IrSdkConsts.CamFocusAt)

<a name="IrSdkConsts.BroadcastMsg"></a>

#### IrSdkConsts.BroadcastMsg
Available command messages.

**Kind**: static enum of [<code>IrSdkConsts</code>](#IrSdkConsts)<br>
**Properties**

| Name | Default | Description |
| --- | --- | --- |
| CamSwitchPos | <code>0</code> | Switch cam, args: car position, group, camera |
| CamSwitchNum | <code>1</code> | Switch cam, args, driver #, group, camera |
| CamSetState | <code>2</code> | Set cam state, args: CameraState, unused, unused |
| ReplaySetPlaySpeed | <code>3</code> | Set replay speed, args: speed, slowMotion, unused |
| ReplaySetPlayPosition | <code>4</code> | Jump to frame, args: RpyPosMode, Frame Number (high, low) |
| ReplaySearch | <code>5</code> | Search things from replay, args: RpySrchMode, unused, unused |
| ReplaySetState | <code>6</code> | Set replay state, args: RpyStateMode, unused, unused |
| ReloadTextures | <code>7</code> | Reload textures, args: ReloadTexturesMode, carIdx, unused |
| ChatCommand | <code>8</code> | Chat commands, args: ChatCommand, subCommand, unused |
| ChatComand | <code>8</code> | Legacy spelling of ChatCommand |
| PitCommand | <code>9</code> | Pit commands, args: PitCommand, parameter |
| TelemCommand | <code>10</code> | Disk telemetry commands, args: TelemCommand, unused, unused |
| FFBCommand | <code>11</code> | *not supported by node-irsdk**: Change FFB settings, args:  FFBCommandMode, value (float, high, low) |
| ReplaySearchSessionTime | <code>12</code> | Search by timestamp, args: sessionNum, sessionTimeMS (high, low) |
| VideoCapture | <code>13</code> | Screenshot and video commands, args: VideoCaptureMode |

<a name="IrSdkConsts.CameraState"></a>

#### IrSdkConsts.CameraState
Camera state
    Camera state is bitfield; use these values to compose a new state.

**Kind**: static enum of [<code>IrSdkConsts</code>](#IrSdkConsts)<br>
**Properties**

| Name | Default | Description |
| --- | --- | --- |
| IsSessionScreen | <code>1</code> | Is driver out of the car |
| IsScenicActive | <code>2</code> | The scenic camera is active (no focus car) |
| CamToolActive | <code>4</code> | Activate camera tool |
| UIHidden | <code>8</code> | Hide UI |
| UseAutoShotSelection | <code>16</code> | Enable auto shot selection |
| UseTemporaryEdits | <code>32</code> | Enable temporary edits |
| UseKeyAcceleration | <code>64</code> | Enable key acceleration |
| UseKey10xAcceleration | <code>128</code> | Enable 10x key acceleration |
| UseMouseAimMode | <code>256</code> | Enable mouse aim |

<a name="IrSdkConsts.RpyPosMode"></a>

#### IrSdkConsts.RpyPosMode
**Kind**: static enum of [<code>IrSdkConsts</code>](#IrSdkConsts)<br>
**Properties**

| Name | Default | Description |
| --- | --- | --- |
| Begin | <code>0</code> | Frame number is relative to beginning |
| Current | <code>1</code> | Frame number is relative to current frame |
| End | <code>2</code> | Frame number is relative to end |

<a name="IrSdkConsts.RpySrchMode"></a>

#### IrSdkConsts.RpySrchMode
**Kind**: static enum of [<code>IrSdkConsts</code>](#IrSdkConsts)<br>
**Properties**

| Name | Default |
| --- | --- |
| ToStart | <code>0</code> |
| ToEnd | <code>1</code> |
| PrevSession | <code>2</code> |
| NextSession | <code>3</code> |
| PrevLap | <code>4</code> |
| NextLap | <code>5</code> |
| PrevFrame | <code>6</code> |
| NextFrame | <code>7</code> |
| PrevIncident | <code>8</code> |
| NextIncident | <code>9</code> |

<a name="IrSdkConsts.RpyStateMode"></a>

#### IrSdkConsts.RpyStateMode
**Kind**: static enum of [<code>IrSdkConsts</code>](#IrSdkConsts)<br>
**Properties**

| Name | Default | Description |
| --- | --- | --- |
| EraseTape | <code>0</code> | Clear any data in the replay tape (works only if replay spooling disabled) |

<a name="IrSdkConsts.ReloadTexturesMode"></a>

#### IrSdkConsts.ReloadTexturesMode
**Kind**: static enum of [<code>IrSdkConsts</code>](#IrSdkConsts)<br>
**Properties**

| Name | Default |
| --- | --- |
| All | <code>0</code> |
| CarIdx | <code>1</code> |

<a name="IrSdkConsts.ChatCommand"></a>

#### IrSdkConsts.ChatCommand
**Kind**: static enum of [<code>IrSdkConsts</code>](#IrSdkConsts)<br>
**Properties**

| Name | Default | Description |
| --- | --- | --- |
| Macro | <code>0</code> | Macro, give macro num (0-15) as argument |
| BeginChat | <code>1</code> | Open up a new chat window |
| Reply | <code>2</code> | Reply to last private chat |
| Cancel | <code>3</code> | Close chat window |

<a name="IrSdkConsts.PitCommand"></a>

#### IrSdkConsts.PitCommand
**Kind**: static enum of [<code>IrSdkConsts</code>](#IrSdkConsts)<br>
**Properties**

| Name | Default | Description |
| --- | --- | --- |
| Clear | <code>0</code> | Clear all pit checkboxes |
| WS | <code>1</code> | Clean the winshield, using one tear off |
| Fuel | <code>2</code> | Request fuel, optional argument: liters |
| LF | <code>3</code> | Request new left front, optional argument: pressure in kPa |
| RF | <code>4</code> | Request new right front, optional argument: pressure in kPa |
| LR | <code>5</code> | Request new left rear, optional argument: pressure in kPa |
| RR | <code>6</code> | Request new right rear, optional argument: pressure in kPa |
| ClearTires | <code>7</code> | Clear tire pit checkboxes |
| FR | <code>8</code> | Request a fast repair |
| ClearWS | <code>9</code> | Disable clear windshield |
| ClearFR | <code>10</code> | Disable fast repair |
| ClearFuel | <code>11</code> | Disable refueling |
| TC | <code>12</code> | Select tire compound by index |

<a name="IrSdkConsts.VideoCaptureMode"></a>

#### IrSdkConsts.VideoCaptureMode
**Kind**: static enum of [<code>IrSdkConsts</code>](#IrSdkConsts)<br>
**Properties**

| Name | Default |
| --- | --- |
| TriggerScreenShot | <code>0</code> |
| StartVideoCapture | <code>1</code> |
| EndVideoCapture | <code>2</code> |
| ToggleVideoCapture | <code>3</code> |
| ShowVideoTimer | <code>4</code> |
| HideVideoTimer | <code>5</code> |

<a name="IrSdkConsts.TelemCommand"></a>

#### IrSdkConsts.TelemCommand
**Kind**: static enum of [<code>IrSdkConsts</code>](#IrSdkConsts)<br>
**Properties**

| Name | Default | Description |
| --- | --- | --- |
| Stop | <code>0</code> | Turn telemetry recording off |
| Start | <code>1</code> | Turn telemetry recording on |
| Restart | <code>2</code> | Write current file to disk and start a new one |

<a name="IrSdkConsts.CamFocusAt"></a>

#### IrSdkConsts.CamFocusAt
When switching camera, these can be used instead of car number / position

**Kind**: static enum of [<code>IrSdkConsts</code>](#IrSdkConsts)<br>
**Properties**

| Name | Default | Description |
| --- | --- | --- |
| Incident | <code>-3</code> |  |
| Leader | <code>-2</code> |  |
| Exciting | <code>-1</code> |  |
| Driver | <code>0</code> | Use car number / position instead of this |

<a name="setState"></a>

### setState(state)
Change camera tool state

**Kind**: global function

| Param | Type | Description |
| --- | --- | --- |
| state | [<code>CameraState</code>](#IrSdkConsts.CameraState) | new state |


```js
// hide UI and enable mouse aim
var States = iracing.Consts.CameraState
var state = States.CamToolActive | States.UIHidden | States.UseMouseAimMode
iracing.camControls.setState(state)
```
<a name="switchToCar"></a>

### switchToCar(carNum, [camGroupNum], [camNum])
Switch camera, focus on car

**Kind**: global function

| Param | Type | Description |
| --- | --- | --- |
| carNum | <code>Integer</code> \| <code>String</code> \| [<code>CamFocusAt</code>](#IrSdkConsts.CamFocusAt) | Car to focus on |
| [camGroupNum] | <code>Integer</code> | Select camera group |
| [camNum] | <code>Integer</code> | Select camera |


```js
// show car #2
iracing.camControls.switchToCar(2)

```

```js
// show car #02
iracing.camControls.switchToCar('02')

```

```js
// show leader
iracing.camControls.switchToCar('leader')

```

```js
// show car #2 using cam group 3
iracing.camControls.switchToCar(2, 3)
```
<a name="switchToPos"></a>

### switchToPos(position, [camGroupNum], [camNum])
Switch camera, focus on position

**Kind**: global function

| Param | Type | Description |
| --- | --- | --- |
| position | <code>Integer</code> \| [<code>CamFocusAt</code>](#IrSdkConsts.CamFocusAt) | Position to focus on |
| [camGroupNum] | <code>Integer</code> | Select camera group |
| [camNum] | <code>Integer</code> | Select camera |


```js
iracing.camControls.switchToPos(2) // show P2
```
<a name="play"></a>

### play()
Play replay

**Kind**: global function

```js
iracing.playbackControls.play()
```
<a name="pause"></a>

### pause()
Pause replay

**Kind**: global function

```js
iracing.playbackControls.pause()
```
<a name="fastForward"></a>

### fastForward([speed])
fast-forward replay

**Kind**: global function

| Param | Type | Default | Description |
| --- | --- | --- | --- |
| [speed] | <code>Integer</code> | <code>2</code> | FF speed, something between 2-16 works |


```js
iracing.playbackControls.fastForward() // double speed FF
```
<a name="rewind"></a>

### rewind([speed])
rewind replay

**Kind**: global function

| Param | Type | Default | Description |
| --- | --- | --- | --- |
| [speed] | <code>Integer</code> | <code>2</code> | RW speed, something between 2-16 works |


```js
iracing.playbackControls.rewind() // double speed RW
```
<a name="slowForward"></a>

### slowForward([divider])
slow-forward replay, slow motion

**Kind**: global function

| Param | Type | Default | Description |
| --- | --- | --- | --- |
| [divider] | <code>Integer</code> | <code>2</code> | divider of speed, something between 2-17 works |


```js
iracing.playbackControls.slowForward(2) // half speed
```
<a name="slowBackward"></a>

### slowBackward([divider])
slow-backward replay, reverse slow motion

**Kind**: global function

| Param | Type | Default | Description |
| --- | --- | --- | --- |
| [divider] | <code>Integer</code> | <code>2</code> | divider of speed, something between 2-17 works |


```js
iracing.playbackControls.slowBackward(2) // half speed RW
```
<a name="search"></a>

### search(searchMode)
Search things from replay

**Kind**: global function

| Param | Type | Description |
| --- | --- | --- |
| searchMode | [<code>RpySrchMode</code>](#IrSdkConsts.RpySrchMode) | what to search |


```js
iracing.playbackControls.search('nextIncident')
```
<a name="searchTs"></a>

### searchTs(sessionNum, sessionTimeMS)
Search timestamp

**Kind**: global function

| Param | Type | Description |
| --- | --- | --- |
| sessionNum | <code>Integer</code> | Session number |
| sessionTimeMS | <code>Integer</code> | Session time in milliseconds |


```js
// jump to 2nd minute of 3rd session
iracing.playbackControls.searchTs(2, 2*60*1000)
```
<a name="searchFrame"></a>

### searchFrame(frameNum, rpyPosMode)
Go to frame. Frame counting can be relative to begin, end or current.

**Kind**: global function

| Param | Type | Description |
| --- | --- | --- |
| frameNum | <code>Integer</code> | Frame number |
| rpyPosMode | [<code>RpyPosMode</code>](#IrSdkConsts.RpyPosMode) | Is frame number relative to begin, end or current frame |


```js
iracing.playbackControls.searchFrame(1, 'current') // go to 1 frame forward
```

## Development

Run `npm ci` in the checkout to install the locked dependencies and build the native addon.

* `npm test` runs the offline JavaScript, native snapshot and TypeScript checks.
* `npm run smoke-test` checks live telemetry and session data. It fails after 15 seconds without a loaded session or replay.
* `npm run rebuild` recompiles the addon.
* `npm run ready` rebuilds, runs offline checks and regenerates the README.
* `npm run write-samples` refreshes the sample JSON with live data and replaces driver names and account identifiers. Review the output before sharing.
* `npm run prepare-release` runs the offline checks, live smoke test, sample refresh, type checks against the new samples, dependency audit and package preview. Use a private Test Drive. This command does not publish or tag a release.

## Publishing

Creating a GitHub Release triggers `.github/workflows/npm-publish.yml`. After CI passes, the publish job uses [npm trusted publishing](https://docs.npmjs.com/trusted-publishers/) with GitHub Actions OIDC. Merging a PR or pushing a tag alone does not publish.

In the npm package settings, authorize the GitHub repository `Friss/iracing-sdk-js` and workflow filename `npm-publish.yml`. Leave the environment empty and allow direct `npm publish`. No npm token is required.

## License

Released under the [MIT License](https://github.com/friss/iracing-sdk-js/blob/main/LICENSE).

## Credits
Originally based on [node-irsdk](https://github.com/apihlaja/node-irsdk) by [apihlaja](https://github.com/apihlaja).

Parts of original irsdk used, license available here: https://github.com/friss/iracing-sdk-js/blob/main/src/cpp/irsdk/irsdk_defines.h (BSD-3-Clause)
