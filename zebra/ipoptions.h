// SPDX-License-Identifier: GPL-2.0-or-later
/* IP proxy-arp / icmp redirecs settings.
 * Copyright (C) 1999 Kunihiro Ishiguro
 */

#ifndef _ZEBRA_IPOPTIONS_H
#define _ZEBRA_IPOPTIONS_H

#ifdef __cplusplus
extern "C" {
#endif

extern int ipproxyarp(const char if_name[]);
extern int ipproxyarp_on(const char if_name[]);
extern int ipproxyarp_off(const char if_name[]);

extern int ipredirects(const char if_name[]);
extern int ipredirects_on(const char if_name[]);
extern int ipredirects_off(const char if_name[]);

#ifdef __cplusplus
}
#endif

#endif /* _ZEBRA_IPOPTIONS_H */