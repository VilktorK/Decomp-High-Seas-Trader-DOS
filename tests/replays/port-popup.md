# Replay: port-popup

`tests/replays/port-popup.txt`: the second scene of the spawn set. A new English captain buys one chart in Liverpool (so
the port list has revealed ports), leaves port with no spawn (g_tavernOutcomeUnk stays -1), then at sea opens the cabin,
Browse charts, LIST, and clicks the first revealed port of the list (x 50, y 15).

Run it:

    tools/box python3 tools/replay.py tests/replays/port-popup.txt --original --twice --functions

Result: `port-popup: 2327 pictures, 91100 ms: end of the replay`. The output is in `build/replay/port-popup/`.

## Functions reached (`--functions`)

| Address | Name | Reached by |
|---|---|---|
| 0x29E7A | PlacePortPopup | RunPortListScreen (LIST at sea, list slot 0) |
