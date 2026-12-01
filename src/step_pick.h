// The step chips' taps (the forecast time picker): a tap on +3h, +6h or +12h holds the Chart at that step
// (POST /api/forecast-step), and Now lets it step by itself again from Now. Plain C++, so it's unit tested on the host
// (test/test_step_pick); ui.cpp draws what it says.
//
// A tap shows at once (the tapped chip held, or Now lit) until the Chart has answered and a poll after the answer has
// come; then the Chart's /api/live is the truth again. A tap the Chart refused (or that never got there) goes back to
// what the Chart says, and a message says why. Each tap has the number MapClient::requestStep() gave its command, and
// the answer carries it back, so only the last tap's answer ends the wait.
#pragma once

#include <cstdint>
#include <cstdio>
#include <string>

#include "map_state.h"

namespace step_pick {

// A step command still in MapClient's queue after this long is dropped, not sent (as a skip's: skips::kQueuedMs)
constexpr uint32_t kQueuedMs = 20000;
// A tap shows this long at most without its answer: kQueuedMs and one request (3 s to connect, 5 s to answer) later
constexpr uint32_t kWaitMs = 30000;

// What a tap on a chip does
enum class Tap {
  Ask,       // send it: requestStep(index), then asked()
  OldChart,  // "Update the Chart to pick a time": it doesn't say what's held, nor has /api/forecast-step
};

inline Tap tap(const MapLive& live) { return live.hasStepPin ? Tap::Ask : Tap::OldChart; }

// What an answer was, so what to say about it (a problem only)
enum class Said {
  Nothing,   // it worked, or it's an older tap's answer: no message (the chips show it)
  Failed,    // "Couldn't pick +6h": refused (400, 409: the visualizer changed meanwhile), no answer, or not sent
  OldChart,  // "Update the Chart to pick a time": a 404 or 405 (a Chart without /api/forecast-step)
};

// What the chips show
struct Shown {
  int lit = -1;          // the step the Chart is on while it steps by itself: lit as the running visualizer is
  int held = -1;         // the step held: yellow
  int secondsLeft = -1;  // how long the held step is still held, now; -1 when not known (or none held)
};

// The held step's seconds left at `now` (our millis()), from the poll's stepPinSeconds at rxMillis, rounded up as
// the Chart rounds it; 0 once it's run out (the next poll says what's next), -1 when not known
inline int secondsLeft(const MapLive& live, uint32_t now) {
  if (!live.stepPinned || live.stepPinSeconds < 0) return -1;
  int64_t ms = (int64_t)live.stepPinSeconds * 1000 - (int64_t)(uint32_t)(now - live.rxMillis);
  return ms <= 0 ? 0 : (int)((ms + 999) / 1000);
}

// "back to auto in" text: 12:34, or 120:00 for the longest hold
inline std::string clock(int secs) {
  if (secs < 0) secs = 0;
  char text[16];
  snprintf(text, sizeof(text), "%d:%02d", secs / 60, secs % 60);
  return text;
}

class Pick {
 public:
  // The tap's command was queued as number `seq` (MapClient::requestStep()'s): it shows at once. 0 (the queue was
  // full) is nothing: no answer will come.
  void asked(uint32_t seq, int index, uint32_t now) {
    if (!seq) return;
    seq_ = seq;
    index_ = index;
    at_ = now;
    state_ = State::Waiting;
  }

  // The Chart's answer to command a.seq (a dropped one's too). An older tap's answer says nothing: a newer tap's is
  // still to come.
  Said answered(const StepAnswer& a) {
    if (state_ != State::Waiting || a.seq != seq_) return Said::Nothing;
    if (a.ok) {
      state_ = State::Settling;  // shown till a poll from after it
      return Said::Nothing;
    }
    state_ = State::None;
    return a.httpCode == 404 || a.httpCode == 405 ? Said::OldChart : Said::Failed;
  }

  // A new /api/live answer came: after an answer, it's the truth again
  void polled() {
    if (state_ == State::Settling) state_ = State::None;
  }

  // A tap whose answer never came (a switch to another Chart drops the command) shows the Chart's step again
  void expire(uint32_t now) {
    if (state_ != State::None && now - at_ >= kWaitMs) state_ = State::None;
  }

  bool waiting() const { return state_ != State::None; }

  // What the chips show: the tap while it's on its way, else the Chart's step
  Shown shown(const MapLive& live, uint32_t now) const {
    Shown s;
    if (state_ != State::None) {
      if (index_ > 0) {
        s.held = index_;
        // a tap on the step held already starts its time again: its old count shows till the Chart's new one
        if (live.stepPinned && live.stepIndex == index_) s.secondsLeft = secondsLeft(live, now);
      } else {
        s.lit = 0;  // Now: stepping again, from Now
      }
      return s;
    }
    if (live.stepPinned) {
      s.held = live.stepIndex;
      s.secondsLeft = secondsLeft(live, now);
    } else {
      s.lit = live.stepIndex;
    }
    return s;
  }

 private:
  enum class State { None, Waiting, Settling };
  State state_ = State::None;
  uint32_t seq_ = 0;
  int index_ = -1;
  uint32_t at_ = 0;
};

}  // namespace step_pick
