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
[Album]    AlbumView.open(0, remembered, -1) -> pick the next round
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

`StageArtView` scales the real number of cleared lines to these steps. If the real line counts match this table, the art moves exactly one step per line.

### How to use

```cpp
// House
prologue.start(stage);           // 0: opening, 1: sandwich, 2: burger
prologue.handle(command); prologue.update(dtMs); prologue.draw(console);
if (prologue.finished()) { /* open the album */ }

// Album
album.open(stage, remembered, clearedRound); // remembered: 12 bools from StoryArt, first time: clearedRound = -1
if (album.hasPick()) { album.clearPick(); /* play the next round */ }   // the album only lets you pick the next round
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

## 3. How the art follows the game logic

The rules live in the game logic. The art only reads them and never counts or decides anything on its own.

| What | Who owns it | How the art reads it |
|---|---|---|
| Lines cleared in the current round | `PhotoProgress` | `StageArtView` reads `linesUntilNextPiece()` on `LinesCleared` and scales it to the round's `goal()` steps (3 real lines per round, `config::kLinesPerPiece`) |
| Which round is being played | `StoryArt::currentSlot()` | `StoryArt` calls `StageArtView::showRound(slot)`; the art never moves to the next round by itself |
| Round end | `PieceFilled` event | the round plays its ending; when `endingDone()` is true, `wantsPause()` turns false and the scene opens the album |
| Boss effects | `Boss` and its gimmick (from photo 2/4) | fog and erase warnings come from `Board::isHidden()` / `isMarked()` through `BoardOverlay`; `BossTriggered` calls `RoundScene::onBossTriggered()` (Bedroom: the snatch) |
| Cleared rounds | `StoryArt::remembered()` | `AlbumView::open()` and `MemoryBookView::open()` receive it; the album lets you pick only the next round |
| Pills | `Inventory` | `PlayStateReader::pillCount()` |

Art-only story beats (Bedroom eyes and chest, Interview questions, Today's bills, deadline and years going by) stay as they are, but nothing in the art may look like a rule the game does not have.

### Still to do (shared)

- `docs/class_diagram.drawio` does not have the ui classes yet: `RoundScene` and the 12 rounds, `StageArtView`, `AlbumView`, `AlbumScreen`, `PrologueView`, `EndingView`, `MenuView`, `SettingsView`, `MemoryBookView`, `GameOverView`, `SessionPlayState`, `EmptyPlayState`, and `StoryArt` in flow. It is a shared file, so open a PR and get everyone's approval.
