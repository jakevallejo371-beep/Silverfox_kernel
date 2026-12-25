#ifndef SYSTEM_CMD_H
#define SYSTEM_CMD_H

void shutdown(int argc, const char** args);
void printTitle(int argc, const char** args);
void test_interrupt_handler_caller(int argc, const char** args);
void test_interrupt_handler_output(int argc, const char** args);
void reboot(int argc, const char** args);
void cmd_info(int argc, const char** args);

#endif //SYSTEM_CMD_H