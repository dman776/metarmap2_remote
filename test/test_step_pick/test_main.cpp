// The step chips' taps and the held step's countdown (step_pick.h), on the host.
#include <unity.h>

#include "step_pick.h"

using step_pick::Pick;
using step_pick::Said;
using step_pick::Shown;
using step_pick::Tap;

void setUp() {}
void tearDown() {}

static MapLive stepping(int index) {
  MapLive live;
  live.valid = true;
  live.stepLabels = {"Now", "+3h", "+6h", "+12h"};
  live.stepIndex = index;
  live.hasStepPin = true;
  return live;
}

static MapLive held(int index, int seconds, uint32_t rx) {
  MapLive live = stepping(index);
  live.stepPinned = true;
  live.stepPinnedIndex = index;
  live.stepPinSeconds = seconds;
  live.rxMillis = rx;
  return live;
}

static StepAnswer answer(uint32_t seq, int index, int code, bool ok, const char* reason = "") {
  StepAnswer a;
  a.seq = seq;
  a.index = index;
  a.httpCode = code;
  a.ok = ok;
  a.reason = reason;
  return a;
}

void test_shows_the_chart() {
  Pick p;
  Shown s = p.shown(stepping(2), 0);
  TEST_ASSERT_EQUAL_INT(2, s.lit);
  TEST_ASSERT_EQUAL_INT(-1, s.held);
  TEST_ASSERT_EQUAL_INT(-1, s.secondsLeft);

  s = p.shown(held(3, 600, 1000), 1000);
  TEST_ASSERT_EQUAL_INT(-1, s.lit);
  TEST_ASSERT_EQUAL_INT(3, s.held);
  TEST_ASSERT_EQUAL_INT(600, s.secondsLeft);
  TEST_ASSERT_FALSE(p.waiting());
}

void test_old_chart() {
  MapLive older = stepping(1);
  older.hasStepPin = false;
  TEST_ASSERT_TRUE(step_pick::tap(older) == Tap::OldChart);
  TEST_ASSERT_TRUE(step_pick::tap(stepping(1)) == Tap::Ask);
  // and its 404, should a tap get there
  Pick p;
  p.asked(1, 2, 0);
  TEST_ASSERT_TRUE(p.answered(answer(1, 2, 404, false)) == Said::OldChart);
  p.asked(2, 2, 0);
  TEST_ASSERT_TRUE(p.answered(answer(2, 2, 405, false)) == Said::OldChart);
  TEST_ASSERT_FALSE(p.waiting());
}

void test_tap_shows_at_once_till_a_poll_after_the_answer() {
  Pick p;
  p.asked(7, 2, 1000);
  TEST_ASSERT_TRUE(p.waiting());
  // the poll that was on its way: still the tap
  p.polled();
  Shown s = p.shown(stepping(0), 1100);
  TEST_ASSERT_EQUAL_INT(2, s.held);
  TEST_ASSERT_EQUAL_INT(-1, s.lit);
  TEST_ASSERT_EQUAL_INT(-1, s.secondsLeft);  // not known till the Chart says
  // the answer: still the tap, till a poll after it
  TEST_ASSERT_TRUE(p.answered(answer(7, 2, 200, true)) == Said::Nothing);
  TEST_ASSERT_TRUE(p.waiting());
  TEST_ASSERT_EQUAL_INT(2, p.shown(stepping(0), 1200).held);
  p.polled();
  TEST_ASSERT_FALSE(p.waiting());
  s = p.shown(held(2, 900, 1300), 1300);
  TEST_ASSERT_EQUAL_INT(2, s.held);
  TEST_ASSERT_EQUAL_INT(900, s.secondsLeft);
}

void test_retap_held_keeps_its_count() {
  Pick p;
  MapLive live = held(2, 600, 1000);
  p.asked(4, 2, 2000);  // the step held already
  Shown s = p.shown(live, 2000);
  TEST_ASSERT_EQUAL_INT(2, s.held);
  TEST_ASSERT_EQUAL_INT(599, s.secondsLeft);
  p.asked(5, 3, 2000);  // another step: its count isn't known yet
  s = p.shown(live, 2000);
  TEST_ASSERT_EQUAL_INT(3, s.held);
  TEST_ASSERT_EQUAL_INT(-1, s.secondsLeft);
}

void test_now_lights_now() {
  Pick p;
  p.asked(3, 0, 0);
  Shown s = p.shown(held(2, 100, 0), 0);
  TEST_ASSERT_EQUAL_INT(0, s.lit);
  TEST_ASSERT_EQUAL_INT(-1, s.held);
  TEST_ASSERT_EQUAL_INT(-1, s.secondsLeft);
}

void test_refused_goes_back() {
  Pick p;
  p.asked(4, 3, 0);
  TEST_ASSERT_TRUE(p.answered(answer(4, 3, 409, false, "no_steps")) == Said::Failed);
  TEST_ASSERT_FALSE(p.waiting());
  TEST_ASSERT_EQUAL_INT(1, p.shown(stepping(1), 0).lit);

  p.asked(5, 1, 0);
  TEST_ASSERT_TRUE(p.answered(answer(5, 1, 400, false, "invalid")) == Said::Failed);
  p.asked(6, 1, 0);
  TEST_ASSERT_TRUE(p.answered(answer(6, 1, -1, false)) == Said::Failed);  // no answer, or not sent
  TEST_ASSERT_FALSE(p.waiting());
}

void test_only_the_last_taps_answer_counts() {
  Pick p;
  p.asked(8, 1, 0);
  p.asked(9, 3, 10);
  // the first tap's answer: the second still shows
  TEST_ASSERT_TRUE(p.answered(answer(8, 1, 400, false)) == Said::Nothing);
  TEST_ASSERT_TRUE(p.waiting());
  TEST_ASSERT_EQUAL_INT(3, p.shown(stepping(0), 20).held);
  TEST_ASSERT_TRUE(p.answered(answer(9, 3, 200, true)) == Said::Nothing);
  // an answer with nothing waiting says nothing
  Pick idle;
  TEST_ASSERT_TRUE(idle.answered(answer(1, 1, 500, false)) == Said::Nothing);
}

void test_unqueued_tap_is_nothing() {
  Pick p;
  p.asked(0, 2, 0);
  TEST_ASSERT_FALSE(p.waiting());
  TEST_ASSERT_EQUAL_INT(1, p.shown(stepping(1), 0).lit);
}

void test_expire() {
  Pick p;
  p.asked(1, 2, 0xFFFFF000u);  // wrapping round
  p.expire(0xFFFFF000u + step_pick::kWaitMs - 1);
  TEST_ASSERT_TRUE(p.waiting());
  p.expire(0xFFFFF000u + step_pick::kWaitMs);
  TEST_ASSERT_FALSE(p.waiting());
  // after an ok answer too, should no poll come (a switch to another Chart)
  p.asked(2, 2, 100);
  p.answered(answer(2, 2, 200, true));
  p.expire(100 + step_pick::kWaitMs);
  TEST_ASSERT_FALSE(p.waiting());
}

void test_seconds_left() {
  MapLive live = held(2, 754, 5000);
  TEST_ASSERT_EQUAL_INT(754, step_pick::secondsLeft(live, 5000));
  TEST_ASSERT_EQUAL_INT(754, step_pick::secondsLeft(live, 5999));  // rounded up, as the Chart rounds it
  TEST_ASSERT_EQUAL_INT(753, step_pick::secondsLeft(live, 6000));
  TEST_ASSERT_EQUAL_INT(0, step_pick::secondsLeft(live, 5000 + 754 * 1000));
  TEST_ASSERT_EQUAL_INT(0, step_pick::secondsLeft(live, 5000 + 900 * 1000));  // run out, no poll yet
  live = held(2, 10, 0xFFFFFC18u);                                            // wrapping round
  TEST_ASSERT_EQUAL_INT(9, step_pick::secondsLeft(live, 0xFFFFFC18u + 1000));
  live.stepPinSeconds = -1;  // not known
  TEST_ASSERT_EQUAL_INT(-1, step_pick::secondsLeft(live, 0));
  TEST_ASSERT_EQUAL_INT(-1, step_pick::secondsLeft(stepping(1), 0));  // not held
}

void test_clock() {
  TEST_ASSERT_EQUAL_STRING("12:34", step_pick::clock(754).c_str());
  TEST_ASSERT_EQUAL_STRING("0:05", step_pick::clock(5).c_str());
  TEST_ASSERT_EQUAL_STRING("0:00", step_pick::clock(0).c_str());
  TEST_ASSERT_EQUAL_STRING("0:00", step_pick::clock(-3).c_str());
  TEST_ASSERT_EQUAL_STRING("120:00", step_pick::clock(7200).c_str());
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_shows_the_chart);
  RUN_TEST(test_old_chart);
  RUN_TEST(test_tap_shows_at_once_till_a_poll_after_the_answer);
  RUN_TEST(test_retap_held_keeps_its_count);
  RUN_TEST(test_now_lights_now);
  RUN_TEST(test_refused_goes_back);
  RUN_TEST(test_only_the_last_taps_answer_counts);
  RUN_TEST(test_unqueued_tap_is_nothing);
  RUN_TEST(test_expire);
  RUN_TEST(test_seconds_left);
  RUN_TEST(test_clock);
  return UNITY_END();
}
