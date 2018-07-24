
#ifndef _STATE_MACHINE_H
#define _STATE_MACHINE_H

enum system_state {
  RUNNING = 0,
  TO_RESET,
  TO_DFU,
  TO_SAFEMODE,
  TO_HEROKU,
  TO_SLEEP,
};

#endif
