# ♟️ Chess Robot

A 3-axis gantry robot built with **VEX IQ** that plays chess against a human on a real board. You move a white piece, tap the button, and the robot finds your move with a touch probe, works out its reply with a chess engine running on the VEX Brain, then picks up and moves its own piece.

**MTE 100 final project, University of Waterloo Mechatronics Engineering (Fall 2026)**
Andrey Kovalskiy · Emilien Lavallee · John Gao · Rux Zhang

[![Chess robot demo](media/demo-preview.gif)](https://youtu.be/xy4Dn1v4L88)

*Preview sped up 12×.* ▶️ [Watch the full demo on YouTube (3.5 min)](https://youtu.be/xy4Dn1v4L88)

<p align="center">
  <img src="media/final-front.jpg" width="45%" alt="Final chess robot, front view">
  <img src="media/final-top.jpg" width="45%" alt="Final chess robot, top view">
</p>

## How it works

1. **Calibrate.** Using the VEX controller, jog the claw over the reference square, then press ✓ on the Brain. All motor encoders zero from there.
2. **Your move.** The Touch LED turns green. Make your move as White and tap the LED.
3. **Scan the board.** The LED turns red and the robot works out which piece moved. For every white piece it builds a mask of the squares that piece could reach, lowers a bumper-switch probe onto the starting square to see if it is now empty, and then probes the candidate empty squares until it finds where the piece went. If the move is ambiguous (e.g. a capture), the options are listed on the Brain screen to pick from.
4. **Think.** The move is passed in algebraic notation (e.g. `e2e4`) to a port of H.G. Muller's [Micro-Max](https://home.hccnet.nl/h.g.muller/max-src2.html) engine running directly on the Brain, which checks it's legal and returns Black's reply.
5. **Move.** The gantry travels to the piece one square at a time (more accurate than long moves), lowers the claw to a depth and grip speed tuned for each piece type, lifts it, carries it over and sets it down.
6. Hold the Touch LED for 3 seconds to end the game and park the gantry.

## Hardware

| Port | Device | Role |
|---|---|---|
| 6 | Motor `GantryX` | Moves the carriage across the board (files) |
| 11 | Motor `GantryZ` | Moves the bridge along the board (ranks) |
| 9 | Motor `GantryY` | Raises and lowers the claw / probe |
| 1 | Motor `Claw` | Opens and closes the gripper |
| 10 | Bumper | Touch probe that detects whether a square is occupied |
| 2 | Touch LED | Turn indicator and "I've moved" button |
| — | VEX IQ Controller | Manual jogging for calibration |

Frame: VEX IQ structure with a VEX metal outer frame, chain/tank-tread-driven linear axes.

## Software

All code lives in [`src/main.cpp`](src/main.cpp) (VEXcode IQ, C++).

- **Board model.** An 8×8 array of piece codes kept in sync with the physical board.
- **Move masks.** Pseudo-legal move generation for pawns, knights, bishops, rooks, queens and kings (with an attacked-square check for the king), used to limit which squares need probing.
- **Move detection.** Probe-based scan described above, plus an on-screen picker for ambiguous moves.
- **Engine.** Micro-Max, de-obfuscated and wrapped with a small `chess_move("e2e4", reply)` interface.
- **Motion.** Encoder-based positioning in motor turns per square, square-by-square stepping, and per-piece grab depth/claw speed tables.

## Building our robot

<p align="center">
  <img src="media/work-in-progress.jpg" width="60%" alt="Chess robot gantry during construction">
</p>

## Limitations

- The human always plays White; the robot plays Black.
- Captured pieces, castling, en passant and promotion aren't handled automatically by the gantry.
- Illegal moves are caught: if the move you play isn't legal, the robot doesn't respond and shows "Illegal move" on the Brain screen.
- The scan only probes squares where a piece could have moved, so a piece knocked onto an unrelated square won't be noticed.

## Credits

The chess engine is based on **Micro-Max** by Harm Geert Muller. The original source is obfuscated, so AI assistance (Anthropic's Claude) was used to adapt it and build an interface for our VEX code. All other code was written by the team.
