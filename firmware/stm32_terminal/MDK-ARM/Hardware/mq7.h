#ifndef __MQ7_H
#define __MQ7_H

#include <stdint.h>

void MQ7_Init(void);           // 预热并校准 R0
uint16_t MQ7_GetCO(void);

#endif
