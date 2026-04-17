# Facade — Test Cases

## What is tested
MediaPlayer facade: delegates to VideoDecoder, AudioDecoder, DisplayRenderer through one `play()` call.

## Why required
Facade must invoke all subsystems correctly and propagate failure without
leaking subsystem complexity to the caller.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-PAT-FAC-FAC-01 | `play("movie.mp4")` returns true | Success path | Assert return == true |
| TC-PAT-FAC-FAC-02 | VideoDecoder invoked with correct filename | Subsystem delegation | Assert `videoDecoder().lastFile() == "movie.mp4"` |
| TC-PAT-FAC-FAC-03 | AudioDecoder invoked with correct filename | Subsystem delegation | Assert `audioDecoder().lastFile() == "movie.mp4"` |
| TC-PAT-FAC-FAC-04 | DisplayRenderer `render()` called | Subsystem delegation | Assert `renderer().wasRendered() == true` |
| TC-PAT-FAC-FAC-05 | Empty filename → returns false, no render | Failure path | `play("")`; assert false and render not called |
