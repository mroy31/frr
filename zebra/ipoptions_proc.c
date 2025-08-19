// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Fetch proxy-arp and icmp-redirects value by reading /proc filesystem.
 * Copyright (C) 2023
 */

#include <zebra.h>

#ifdef GNU_LINUX

#include "log.h"
#include "privs.h"

#include "zebra/ipoptions.h"

extern struct zebra_privs_t zserv_privs;

static const char proc_ipv4_proxy_arp[] =
  "/proc/sys/net/ipv4/conf/%s/proxy_arp";

int ipproxyarp(const char if_name[])
{
  int ret = 0;
  FILE *fp;
  char buf[5];
  int ipproxyarp = 0;
  char proc_if_proxy_arp[150];

  sprintf(proc_if_proxy_arp, proc_ipv4_proxy_arp, if_name);

  fp = fopen(proc_if_proxy_arp, "r");

  if (fp == NULL)
    return -1;

  if (fgets(buf, 2, fp))
    ret = sscanf(buf, "%d", &ipproxyarp);

  fclose(fp);

  if (ret != 1)
    return 0;

  return ipproxyarp;
}

int ipproxyarp_on(const char if_name[])
{
  FILE *fp;
  char proc_if_proxy_arp[150];

  sprintf(proc_if_proxy_arp, proc_ipv4_proxy_arp, if_name);

  frr_with_privs(&zserv_privs) {

    fp = fopen(proc_if_proxy_arp, "w");

    if (fp == NULL) {
      return -1;
    }

    fprintf(fp, "1\n");

    fclose(fp);

  }

  return ipproxyarp(if_name);
}


int ipproxyarp_off(const char if_name[])
{
  FILE *fp;
  char proc_if_proxy_arp[150];

  sprintf(proc_if_proxy_arp, proc_ipv4_proxy_arp, if_name);

  frr_with_privs(&zserv_privs) {

    fp = fopen(proc_if_proxy_arp, "w");

    if (fp == NULL) {
      return -1;
    }

    fprintf(fp, "0\n");

    fclose(fp);

  }

  return ipproxyarp(if_name);
}

static const char proc_ipv4_redirects[] =
  "/proc/sys/net/ipv4/conf/%s/accept_redirects";

int ipredirects(const char if_name[])
{
  int ret = 0;
  FILE *fp;
  char buf[5];
  int ipredirects = 0;
  char proc_if_redirects[150];

  sprintf(proc_if_redirects, proc_ipv4_redirects, if_name);

  fp = fopen(proc_if_redirects, "r");

  if (fp == NULL)
    return -1;

  if (fgets(buf, 2, fp))
    ret = sscanf(buf, "%d", &ipredirects);

  fclose(fp);

  if (ret != 1)
    return 0;

  return ipredirects;
}

int ipredirects_on(const char if_name[])
{
  FILE *fp;
  char proc_if_redirects[150];

  sprintf(proc_if_redirects, proc_ipv4_redirects, if_name);

  frr_with_privs(&zserv_privs) {

    fp = fopen(proc_if_redirects, "w");

    if (fp == NULL) {
      return -1;
    }

    fprintf(fp, "1\n");

    fclose(fp);

  }

  return ipredirects(if_name);
}


int ipredirects_off(const char if_name[])
{
  FILE *fp;
  char proc_if_redirects[150];

  sprintf(proc_if_redirects, proc_ipv4_redirects, if_name);

  frr_with_privs(&zserv_privs) {

    fp = fopen(proc_if_redirects, "w");

    if (fp == NULL) {
      return -1;
    }

    fprintf(fp, "0\n");

    fclose(fp);

  }

  return ipredirects(if_name);
}
#endif /* GNU_LINUX */