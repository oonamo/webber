#ifndef _ACTIONS_H
#define _ACTIONS_H

typedef enum
{
  REQUEST_NOTHING = 0,
  REQUEST_MINIMIZE = (1 << 0),
  REQUEST_MAXIMIZE = (1 << 1),
} Requests;

#endif
