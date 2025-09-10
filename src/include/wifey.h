/**
 * Primary header file for the WIFEY Wi-Fi Network Sniffer.
 * 
 * WIFEY performs its backend frame sniffing and extraction via the Linux
 * nl80211 API.
 */

#ifndef __WIFEY_H__
#define __WIFEY_H__

#include "ptools.h"
#include <linux/nl80211.h>

typedef byte uint8_t

extern byte *nl_get_fam_id(char *family);

#endif //__WIFEY_H__