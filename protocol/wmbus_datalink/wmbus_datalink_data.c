#include "wmbus_datalink_generic.h"

uint8_t staticData_1[]={ 0x0C,  /* Record 1: DIB: Data=8 digit BCD, Function=Instantaneous*/
                          0x13,  /* Record 1: VIB: Unit= Volume(m^3), Multiplier= 1dm^3 */
                          0x27,  /* Record 1: Value LSB */
                          0x04,  /* Record 1: Value: (= 2850427) */
                          0x85,  /* Record 1: Value: (= 2850427) */
                          0x02,  /* Record 1: Value MSB */
                          0x0B,  /* Record 2: DIB: Data=6 digit BCD, Function=Instantaneous*/
                          0x3B,  /* Record 2: VIB: Unit=  Volume Flow(m^3/h), Multiplier= 1dm^3/h */
                          0x27,  /* Record 2: Value LSB */
                          0x01,  /* Record 2: Value   (= 127) */
                          0x00}; /* Record 2: Value MSB */

const uint16_t staticData_1_size = sizeof(staticData_1);

uint8_t staticData_2[]={ 0x89,  /* Record 2: DIF: Data=2 digit BCD, Function=Instantaneous*/
                          0x04,  /* Record 2: DIFE */
                          0xFD,  /* Record 2: VIF */
                          0x22,  /* Record 2: size of block */
                          0x05,  /* Record 2: Value */
                          };

const uint16_t staticData_2_size = sizeof(staticData_2);


uint8_t staticData_3[]={0x19, 0x43, 0x6D, 0x16, 0x02, 0x00, 0x00, 0x80, 
                    0x01, 0x07, 0x8C, 0xA0, 0x11, 0x00, 0x00, 0x01,
                    0x20, 0x59, 0x38, 0x01, 0x00, 0x77, 0x38, 0x01, 
                    0x00, 0x1D
                    };

const uint16_t staticData_3_size = sizeof(staticData_3);

