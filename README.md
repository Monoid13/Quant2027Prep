# QuantPrep

A C++ / Qt Quick mobile app for preparing for quant trading interviews and online assessments.
It runs on Android and iOS, and on desktop for development.

## Games

| Game | What it trains |
| --- | --- |
| **Zetamac Arithmetic** | The classic 120-second speed drill. Addition, subtraction, multiplication and division with configurable operand ranges. There is no submit button: the next problem appears as soon as you type the right answer. |
| **80 in 8** | An Optiver-style numerical test with 80 multiple-choice questions in 8 minutes and negative marking. Questions cover decimals, fractions, percentages, squares, large multiplications and mixed operations, with close distractors. You can review every miss at the end. |
| **Number Sequences** | Find the next term. Rules include arithmetic and geometric progressions, growing or multiplying differences, Fibonacci-style sums, interleaved sequences, alternating operations, powers, primes and more. Each missed sequence shows its rule. |
| **Market Making** | Quote two-way markets on the sum of hidden playing cards against an informed counterparty, under a maximum width. The results split your P&L into edge against fair value and luck. |
| **Bet Sizing (Kelly)** | Size a series of positive- and negative-edge bets. Your bankroll is compared with a Kelly bettor who saw the same outcomes. |

There is also a **Question Bank** for interview questions (it starts empty) and a **Progress** screen with personal bests, averages and score history for every game.

## Project layout

```
core/            Portable C++17 game engines (no Qt dependency)
  include/quantcore/   rational, arithmetic, eighty_in_eight, sequences, market_making, kelly
tests/           Unit tests for the engines (CTest)
app/
  src/           Qt controllers exposed to QML (one per game, plus StatsStore and QuestionBank)
  qml/           User interface
  data/questions.json  Bundled question bank (empty; fill it in)
```

All game logic lives in `core/`, so it can be tested and reused without Qt. The `app/` layer adds timers,
settings persistence and the UI.

## Building

You need Qt 6.4 or later with the Qt Quick, Qt Quick Controls and Qt Qml modules, plus CMake 3.21 or later.

### Desktop (for development)

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x/gcc_64
```

```bash
cmake --build build -j
```

```bash
ctest --test-dir build --output-on-failure
```

```bash
./build/app/QuantPrep
```

To build and test only the engines without Qt, add `-DQUANTPREP_BUILD_APP=OFF` to the first command.

### Android

Install the Android SDK and NDK through Qt Creator or the Qt Maintenance Tool, open `CMakeLists.txt` in Qt Creator,
select an Android kit and press Run. From the command line, use the Android kit's `qt-cmake`:

```bash
/path/to/Qt/6.x/android_arm64_v8a/bin/qt-cmake -S . -B build-android -DCMAKE_BUILD_TYPE=Release -DQT_HOST_PATH=/path/to/Qt/6.x/gcc_64 -DANDROID_SDK_ROOT=$ANDROID_SDK_ROOT -DANDROID_NDK_ROOT=$ANDROID_NDK_ROOT
```

```bash
cmake --build build-android --target apk
```

The APK is written under `build-android/app/android-build/`.

### iOS

```bash
/path/to/Qt/6.x/ios/bin/qt-cmake -S . -B build-ios -G Xcode
```

Open `build-ios/QuantPrep.xcodeproj` in Xcode, choose your signing team and run on a device or simulator.

## Adding questions

You can add questions in three ways:

1. **Bundled with the app.** Put them in `app/data/questions.json` before building.
2. **On the device.** Tap **+ Add** in the Question Bank.
3. **Import.** Paste JSON into **Import** in the Question Bank. Questions added on the device can be copied back out
   as JSON from the same screen.

Format (only `question` is required):

```json
{
  "version": 1,
  "questions": [
    {
      "id": "dice-sum-7",
      "category": "Probability",
      "difficulty": "Easy",
      "source": "Jane Street",
      "question": "Two fair dice are rolled. What is the probability the sum is 7?",
      "answer": "1/6",
      "solution": "6 of the 36 equally likely outcomes sum to 7.",
      "tags": ["dice"]
    }
  ]
}
```

A bare array of question objects also works. If `id` is omitted, one is derived from the question text.
Numeric answers are checked exactly, so `1/6`, `2/12` and `0.5`/`1/2` are matched by value. Text answers are
compared case-insensitively. Difficulty filters expect `Easy`, `Medium` or `Hard`.

## Adding a game

1. Write the engine in `core/` and test it in `tests/core_tests.cpp`.
2. Wrap it in a `QObject` under `app/src/` with `QML_ELEMENT`. Derive from `TimedGame` if it has a countdown.
3. Add a page in `app/qml/`, list the new files in `app/CMakeLists.txt`, and add a `GameCard` on `HomePage.qml`.
4. Record results with `StatsStore.record("<key>", score)` and add the key to `StatsPage.qml`.

## Data storage

Scores (`stats.json`), user questions (`questions.json`) and question progress (`progress.json`) are stored in the
platform's app data directory. Game settings are stored with `QSettings`.
