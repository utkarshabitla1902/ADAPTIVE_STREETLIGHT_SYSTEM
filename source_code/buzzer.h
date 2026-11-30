#ifndef BUZZER_H
#define BUZZER_H

// Initialize buzzer GPIO pin
void InitBuzzer(void);

// Functions to control buzzer ON and OFF
void BuzzerON(void);
void BuzzerOFF(void);

// Functions to generate different buzzer patterns
void BuzzerBeep(void);
void BuzzerDoubleBeep(void);
void BuzzerFaultAlert(void);

#endif
