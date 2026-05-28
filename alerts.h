#ifndef ALERTS_H
#define ALERTS_H

void showNoInput(void);         /* user pressed '=' with no digits typed   */
void showError(void);           /* value out of range or unknown menu key  */
void showUsage(void);           /* invalid key pressed mid numeric entry   */
void showBanner(void);          /* scrolling startup title on LCD          */

#endif
