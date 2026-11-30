# ku-oop2-tetris
[C++]로 구현한 클래식 테트리스 게임입니다. 객체 지향 설계를 학습하기 위해 제작되었습니다.

## 기억을 맞추는 테트리스 (taskcho123 브랜치)

알츠하이머로 기억을 잃어 가는 아버지의 가족 앨범을, 줄을 지워 한 장씩 되찾는 콘솔 스토리 테트리스입니다.
기획은 [docs/기획안.md](docs/기획안.md), 클래스 구조는 [docs/class_diagram.drawio](docs/class_diagram.drawio)(app.diagrams.net에서 열기)를 보면 됩니다.

### 실행 전에 꼭 확인하세요

> **그림이 보이려면 Windows Terminal 1.22 이상에서 실행해야 합니다.**
> `core.exe`를 더블클릭해 예전 콘솔 창(conhost)이 뜨거나 Visual Studio 디버그 콘솔에서 실행하면,
> 게임은 돌아가지만 집·앨범·라운드·메뉴·엔딩 그림이 하나도 보이지 않습니다.

- 그림은 외부 그래픽 라이브러리 없이, 직접 만든 `SixelEncoder`가 Sixel 이스케이프 문자열로 바꿔 콘솔에 출력합니다. 그래서 Sixel을 지원하는 터미널이 필요합니다.
- 버전 확인: Windows Terminal의 **설정 → 정보**에서 1.22 이상인지 봅니다. 낮으면 Microsoft Store에서 업데이트합니다.
- 더블클릭으로도 Windows Terminal이 열리게 하려면: Windows Terminal **설정 → 시작 → 기본 터미널 애플리케이션**을 **Windows 터미널**로 바꿉니다.
- 화면은 100 x 30 칸입니다. 창이 작으면 늘려 주세요.

### 빌드와 실행

| OS | 그림이 보이는 터미널 | 안 보이는 터미널 |
|---|---|---|
| Windows | Windows Terminal 1.22 이상 | 예전 콘솔 창(conhost), Visual Studio 디버그 콘솔 |
| macOS | iTerm2, WezTerm | 기본 "터미널" 앱 |

#### Windows (PowerShell, Windows Terminal에서)

준비: Visual Studio Installer에서 **C++를 사용한 데스크톱 개발** 워크로드를 설치합니다 (CMake 포함). 아래 명령은 **Developer PowerShell for VS**에서 실행합니다.

```powershell
cd ku-oop2-tetris
cmake -S . -B build
cmake --build build --config Debug
.\build\Debug\core.exe            # 효과음 끄기: .\build\Debug\core.exe --mute
```

- Visual Studio로 실행하려면 **파일 → 열기 → 폴더**로 `ku-oop2-tetris`를 열고 시작 항목에서 `core.exe`를 고릅니다. 다만 그림을 보려면 빌드된 `core.exe`를 Windows Terminal에서 실행하세요.
- 효과음(Beep)은 Windows에서만 나옵니다.

#### macOS (iTerm2 또는 WezTerm에서)

준비 (처음 한 번):

```bash
xcode-select --install
brew install cmake
```

빌드와 실행:

```bash
cd ku-oop2-tetris
cmake -S . -B build
cmake --build build
./build/core
```

#### 최신 코드 받기

```bash
git fetch origin
git switch main
git pull
```

### 조작

| 키 | 동작 |
|---|---|
| ← → (A D) | 이동 |
| ↑ (W) | 회전 |
| ↓ (S) | 한 칸 내리기 |
| Space | 바로 떨어뜨리기, 대사 넘기기 |
| 방향키 | 집 장면에서 걷기, 앨범·메뉴에서 고르기 |
| 1 / 2 | 파란 약(속도 감소) / 빨간 약(맨 아래 줄 삭제) |
| Enter | 확인 |
| Esc | 플레이 중 메뉴 열기/닫기, 집 장면(스토리)에서는 스토리 건너뛰기 |
| Q | 플레이 중에는 메뉴 열기, 그 밖의 장면에서는 종료 |

### 게임 흐름

집 (오프닝) → 앨범에서 다음 라운드 고르기 → 플레이 → 앨범 (스테이지마다 4라운드) → 집 → … → 엔딩 → 집 오프닝 (새 게임)

- 집 장면(오프닝, 스테이지 사이 장면)에서는 오른쪽 위에 `SKIP - ESC` 버튼이 보입니다. Esc를 누르면 스토리를 건너뛰고 바로 앨범이 열리고, 앨범에서 라운드를 고르면 게임이 시작됩니다.
- STAGE 1 어린 시절 (호수, 부엌, 해변, 침실), STAGE 2 진학과 취업 (교실, 축구, 대학, 면접), STAGE 3 결혼과 출산 (첫 직장, 결혼식, 아기방, 오늘)
- 줄을 3개 지울 때마다 사진 조각(라운드) 하나가 끝나고, 블록이 빨라집니다. 라운드 끝 연출을 본 뒤 앨범에 기억이 붙습니다.
- 사진이 2/4가 되면 보스가 나타납니다.
  - 짙은 안개: 보드 일부를 가림
  - 엉킨 실타래: 블록 모양을 바꿈
  - 지우개: 쌓인 칸을 지움
- 사진이 4/4가 되면 보스가 물러가고, 앨범 페이지가 넘어가며 다음 집 장면으로 갑니다.
- 플레이 중 Esc를 누르면 메뉴가 열립니다: 계속하기, 기억의 책, 설정 (소리 켜기/끄기), 처음으로 (집 오프닝).
- 실패하면 게임오버 화면에서 지금 라운드부터 다시 하거나 처음으로 돌아갈 수 있습니다.

### 폴더 (tetris/core)

| 폴더 | 내용 |
|---|---|
| `main.cpp` | OS에 맞는 터미널·키보드·사운드 구체 객체를 만들어 `Game`에 주입 |
| `common/` | Point, Rect, TextUtil(UTF-8 변환), Command·ISoundPlayer(로직과 ui가 함께 쓰는 입력 명령·효과음 인터페이스), 예외 계층, GameConfig(모든 수치) |
| `block/` | Tetromino, BlockGenerator(7-bag) |
| `board/` | Board, Cell |
| `play/` | StageSession(한 판 규칙), SpeedController, EventBus(옵저버), PlayContext |
| `stage/` | StageCatalog(스테이지 데이터·보스), PhotoProgress(사진 조각 진행) |
| `boss/` | Boss, BossGimmick → PeriodicGimmick → Blackout / ShapeShift / Forget |
| `medicine/` | Pill → BluePill / RedPill, Inventory |
| `ui/` | Console(화면 버퍼), ITerminal(Windows/ANSI), 키보드 입력(Windows/Posix), 사운드, View 계열(그림 화면), RoundScene 계열(라운드 12개 그림) |
| `flow/` | Game(메인 루프), SceneManager, Scene 계열(집·플레이·앨범·게임오버·엔딩), StoryArt(장면 사이에 이어지는 그림과 진행), SwitchableSound |
