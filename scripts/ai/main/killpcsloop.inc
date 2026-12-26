// The main loop of most monsters. In a safe area it still attacks who comes near, but does not answer a hit.
// The code is in killpcsloopcore.inc, shared with chaoskillpcsloop.inc.
const LOOP_CALM_IN_SAFE_AREA := 0;

include "ai/main/killpcsloopcore";
