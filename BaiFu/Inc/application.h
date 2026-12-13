#ifndef APPLICATION_H
#define APPLICATION_H

#ifdef __cplusplus
extern "C" {
#endif

void AppLoop(void);
void AppPeripheralsInit(void);
void AppQueuesInit(void);

#ifdef __cplusplus
}
#endif

#endif