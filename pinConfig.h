#ifndef PINCONFIG_H
#define PINCONFIG_H

/* BTN0 — P0.1 — EINT0 — dose-acknowledge button */
#define BTN0_PINSEL     0x0000000C      /* PINSEL0[3:2] = 11 selects EINT0 */
#define BTN0_CH         14              /* VIC channel 14                  */
#define BTN0_BIT        2               /* PINSEL0 bit position            */

/* BTN1 — P0.3 — EINT1 — settings / edit button */
#define BTN1_PINSEL     0x000000C0      /* PINSEL0[7:6] = 11 selects EINT1 */
#define BTN1_CH         15              /* VIC channel 15                  */
#define BTN1_BIT        6               /* PINSEL0 bit position            */

/* Buzzer output — P1.24 */
#define BZR_PIN         24

#endif
