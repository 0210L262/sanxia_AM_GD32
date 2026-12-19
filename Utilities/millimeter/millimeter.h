#ifndef MILLIMETER_H
#define MILLIMETER_H

#ifdef __cplusplus
 extern "C" {
#endif

#include "gd32f10x.h"
#include <stdint.h>

extern uint8_t LD2410B_Command[12][30];
extern uint8_t LD2410B_HM_OUT;

void LD2410B_Init (void);
void LD2410B_StartConfigMode (void);
void LD2410B_ExitConfigMode (void);
void LD2410B_SetMaxDistanceAndTime (uint8_t max_distance_gate, uint32_t no_target_time);
void LD2410B_ReadParameters (void);
void LD2410B_EnableEngineeringMode (void);
void LD2410B_DisableEngineeringMode (void);
void LD2410B_SetGateSensitivity (uint8_t gate_num, uint32_t move_sensitivity, uint32_t static_sensitivity);
void LD2410B_GetVersion (void);
void LD2410B_SetResolution (uint8_t resolution);
void LD2410B_ReadResolution (void);
void LD2410B_Reboot (void);
void LD2410B_RestoreFactory (void);

#ifdef __cplusplus
}
#endif

#endif /* MILLIMETER_H */

