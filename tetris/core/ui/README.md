# ui — Finished screens and what each teammate must do (Owner B: Ssok)

Every picture in the game (opening, 12 rounds, album, house, ending) is already in `tetris/core/ui/`.
All art is drawn with code or hand-typed pixel maps only. No image files are loaded (professor's rule).
This document lists **what ui has ready** and **what each owner still has to do**.

---

## 1. Game flow (as drawn)

```
[House opening]  PrologueView.start(0)
  The old man takes his medicine on the living-room sofa and falls asleep -> wakes up as a child
  -> his daughter says "We're heading out for a bit" and leaves
  -> candy (medicine) in the kitchen -> album in the library
[Album]    AlbumView.open(0, -1) -> pick a photo (round)
[Stage 1]  Lake / Kitchen / Beach / Bedroom (boss)       -> album -> PrologueView.start(1) (sandwich)
[Stage 2]  Classroom / Soccer / Uni / Interview (boss)   -> album -> PrologueView.start(2) (burger)
[Stage 3]  Office / Wedding / Nursery / Today (boss)     -> last album page
[Ending]   EndingView.start()
  He puts the album down -> his daughter and son come in: "Dad, how do you feel now?"
  -> "...Better. Much better." -> THE END
```

## 2. What ui has ready

| Group | Classes | Notes |
|---|---|---|
| Play screen | `StageArtView` | Draws the round by reading `StageSession`. While `wantsPause()` is true a cutscene is playing, so stop the falling block |
| Rounds (Stage 1) | `LakeRound`, `KitchenRound`, `BeachRound`, `BedroomRound` | Bedroom is the boss |
| Rounds (Stage 2) | `ClassroomRound`, `SoccerRound`, `UniRound`, `InterviewRound` | Interview is the boss |
| Rounds (Stage 3) | `OfficeRound`, `WeddingRound`, `NurseryRound`, `FadingRound` | Today (FadingRound) is the final boss |
| Album | `AlbumView`, `AlbumScreen` | 3 pages, 12 slots. When a round is cleared, its memory item flies into the album |
| House | `PrologueView`, `HouseScene`, `HouseRooms` | `start(0)` opening, `start(1)` sandwich, `start(2)` burger |
| Ending | `EndingView` | The final scene with his children in the library |
| Menu | `MenuView` | Esc during play: RESUME, MEMORY BOOK, SETTINGS, QUIT TO TITLE, drawn over the dimmed game |
| Settings | `SettingsView` | Sound ON/OFF switch and the full list of controls |
| Memory Book | `MemoryBookView` | Progress of the whole run: all 12 memories, which are remembered, which round is being played now |
| Shared art | `RoundScene` (round base class), `LivingRoom`, `MenuArt.h`, `Stage2UI.h`, `Stage3Art.h` | |

### Lines each round's art uses (`goal()`)

| Round | Lines | Round | Lines | Round | Lines |
|---|---|---|---|---|---|
| Lake | 10 | Classroom | 10 | Office | 10 |
| Kitchen | 10 | Soccer | 10 | Wedding | 10 |
| Beach | 10 | Uni | 12 | Nursery | 10 |
| Bedroom (boss) | 20 | Interview (boss) | 20 | Today (boss) | 25 (part 1: 10 + part 2: 15) |

These are **art steps**, not rules. `StageArtView` reads the real progress from the logic (`PhotoProgress::linesUntilNextPiece()`, `isComplete()`) and scales it to these steps; it never counts lines itself. Right now every round really ends after `config::kLinesPerPiece` (3) lines. If the logic's per-round line counts are changed to match this table, the art moves exactly one step per line with no ui change.

### What the art reads from the logic

| Shown on screen | Logic value (through `PlayStateReader`) |
|---|---|
| Round progress and the round switch | `PhotoProgress::linesUntilNextPiece()`, `isComplete()`, the `PieceFilled` event |
| Boss staging (Bedroom eye -> closet -> chest) | `Boss::isActive()` |
| Fog and erase warnings on the board | `Board::isHidden()`, `Board::isMarked()` |
| Pill panel, pill counts | `Inventory::count()` |
| Blue-pill slowdown (blinking blue box + timer bar) | `SpeedController::slowLeftMs()` |
| Album and Memory Book cleared slots | `StoryArt::remembered()` |

Story events with no rule behind them (Today's bills, deadline, "years go by", wallet) are art only and do not touch the board or the speed.

### How to use

```cpp
// House
prologue.start(stage);           // 0: opening, 1: sandwich, 2: burger
prologue.handle(command); prologue.update(dtMs); prologue.draw(console);
if (prologue.finished()) { /* open the album */ }

// Album
album.open(stage, clearedRound, remembered); // first time: clearedRound = -1, remembered = StoryArt::remembered()
if (album.hasPick()) { int round = album.takePick(); }   // stage * 4 + slot
if (album.stageFinished()) { /* next house scene or the ending */ }

// Menu (call open() right after the game screen was drawn; it copies that picture as the background)
menu.open(art.frame());
menu.handle(command); menu.update(dtMs); menu.draw(console);
switch (menu.choice()) {
    case MenuView::Choice::Resume:      /* back to the game (menu is already closed) */ break;
    case MenuView::Choice::MemoryBook:  book.open(remembered, currentSlot, art.frame()); menu.clearChoice(); break;
    case MenuView::Choice::Settings:    settings.open(soundOn, art.frame()); menu.clearChoice(); break;
    case MenuView::Choice::QuitToTitle: /* go to the title */ break;
    default: break;
}
// Settings: when it closes, read settings.soundOn() and swap BeepSoundPlayer / MuteSoundPlayer
settings.handle(command); if (!settings.isOpen()) { soundOn = settings.soundOn(); }
// Memory Book: remembered = 12 bools (stage * 4 + slot), currentSlot = round being played or -1
book.handle(command); if (!book.isOpen()) { /* back to the menu */ }

// Ending
ending.start();
ending.handle(command); ending.update(dtMs); ending.draw(console);
if (ending.finished()) { /* game over */ }
```

---

## 3. What each teammate must do

Updated for the 2026-11-29 cleanup list (items 1-1 to 1-6, 2-1 to 2-3). B's own items are done on the ui side; these are the parts in other areas.

### D. Joeunseo (scenes, flow, integration) — `flow/*`, `tests/*`

1. (1-5) `AlbumScene`: open the album with `album().open(stage, clearedRound, story.remembered())`. After this, B deletes the old two-argument `open()` and `AlbumScreen` stops tracking cleared slots itself.
2. (Memory Book) `PlayScene::handleMenu()`: pass the real slot being played (`stage * 4 + round`) to `book().open()` instead of `-1`. The overflow was a palette bug inside `MemoryBookView` and is fixed.
3. (2-1) Delete `tests/` and the two `.gitignore` lines. After that, B moves every View's `render()` to `private`.
4. (1-3) Nothing to do: the fake L/R swap was removed from the art, so `StageSession::handle()` does not need to swap input.
5. (2-2) `StoryArt::hasSession()` is only used by the test.

### C. Taegyeong Lee (stages, growth, bosses) — `stage/*`, `boss/*`, `medicine/*`, `play/SpeedController.*`

1. (2-2) **Keep**, the ui reads them now: `PhotoProgress::linesUntilNextPiece()`, `PhotoProgress::isComplete()`, `Boss::isActive()`, `SpeedController::slowLeftMs()`.
   Still unused by the ui: `PhotoProgress::pieces()`, `PhotoProgress::isHalf()`, `SpeedController::isSlowed()`.
2. (1-6) Not shown on screen, can be deleted: `Boss::name()`, `symptom()`, `entranceLine()`, `statusText()` and `StageConfig::title`, `period`, `blockTheme`. They are Korean text, and the round art uses an ASCII pixel font with no place for them.
3. (1-1) Line table: either choice works. Keep 3 lines per round (nothing to do), or put the table above into the logic as per-round goals (the art then moves one step per line).
4. (1-2) Boss timing: either choice works. The art follows `Boss::isActive()`, so moving the boss to round 4 only needs the `StageCatalog`/`Boss` change.
5. (1-4) Today's events are now art only (the fake shredded paper on the board and the "FASTER!" banner are gone). No new gimmick is needed unless the team wants real ones.
6. (1-5) `stage/Album` and `PhotoArt` are not read by the ui. Round and memory names still live in `AlbumScreen`; move them to `StageCatalog` only if the team decides to.

### A. Hanbi Lim (Tetris core) — `block/*`, `board/*`

1. Nothing for the ui. `Board::addCell` is no longer needed (the paper blocks were removed).
2. (2-2) `Tetromino::rotation()` is only used by the test.

### Everyone — shared files

1. `docs/class_diagram.drawio`: `PlayStateReader` gained `linesToNextPiece()`, `photoComplete()`, `bossActive()`, `slowLeftMs()`; `BedroomRound::swapLeftRight()` and the `specialEvent()` functions are gone; `AlbumView`/`AlbumScreen` have the new `open(..., remembered)`.
2. (2-1) `README.md` test section and the `CLAUDE.md` check line must change when `tests/` is deleted.
