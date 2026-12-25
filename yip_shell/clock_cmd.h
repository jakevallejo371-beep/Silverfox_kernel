#ifndef CLOCK_CMD_H
#define CLOCK_CMD_H

#include <stdint.h>

void cmd_sleep(int argc, const char** args);

struct date
{
    uint8_t month;
    uint8_t day;
    uint16_t year;
};

void cmd_date(int argc, const char** args);
void cmd_time(int argc, const char** args);

#endif //CLOCK_CMD_H