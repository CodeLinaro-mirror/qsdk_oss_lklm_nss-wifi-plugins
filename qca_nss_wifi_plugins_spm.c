/*
 * Copyright (c) 2024 Qualcomm Innovation Center, Inc. All rights reserved.
 *
 * Permission to use, copy, modify, and/or distribute this software for any
 * purpose with or without fee is hereby granted, provided that the above
 * copyright notice and this permission notice appear in all copies.
 *
 * THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES
 * WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF
 * MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR
 * ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
 * WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN
 * ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF
 * OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
 */

#include <linux/kernel.h>
#include <linux/netfilter.h>
#include <linux/etherdevice.h>
#include <linux/netdevice.h>
#include <linux/if_vlan.h>
#include <linux/version.h>
#include <linux/notifier.h>

#include "qca_nss_wifi_plugins.h"

/*
 * qca_nss_wifi_plugins_emesh_sp_wlan_rule_query()
 * 	Validate wifi_metadata from WLAN deriver
 */
static inline bool qca_nss_wifi_plugins_emesh_sp_wlan_rule_query(struct emesh_sp_wifi_plugin_metadata *wifi_metadata)
{
	struct qca_sawf_wifi_port_params wifi_param = {0};

	wifi_param.ssid = kzalloc(strlen(wifi_metadata->ssid) + 1, GFP_ATOMIC);
	memcpy(wifi_param.ssid, wifi_metadata->ssid, strlen(wifi_metadata->ssid) + 1);
	wifi_param.ac = wifi_metadata->access_class;
	wifi_param.priority = wifi_metadata->priority;
	wifi_param.pcp = wifi_metadata->pcp;
	wifi_param.valid_flags = wifi_metadata->valid_flags;
	wifi_param.dscp = wifi_metadata->dscp;
	wifi_param.ssid_len = wifi_metadata->ssid_len;
	wifi_param.ta_mac = (uint8_t *)kzalloc(ETH_ALEN * sizeof(uint8_t), GFP_ATOMIC);
	ether_addr_copy(wifi_param.ta_mac, wifi_metadata->ta_mac);
	wifi_param.ra_mac = (uint8_t *)kzalloc(ETH_ALEN * sizeof(uint8_t), GFP_ATOMIC);
	ether_addr_copy(wifi_param.ra_mac, wifi_metadata->ra_mac);
	wifi_param.bssid = (uint8_t *)kzalloc(ETH_ALEN * sizeof(uint8_t), GFP_ATOMIC);
	ether_addr_copy(wifi_param.bssid, wifi_metadata->bssid);

	/*
	 * Get bitmap for Radio band
	 * 	BAND 2G: BIT 1
	 * 	BAND 5G: BIT 2
	 * 	BAND 5GH: BIT 3
	 * 	BAND 5GL: BIT 4
	 * 	BAND 6G: BIT 5
	 */
	if (wifi_metadata->radio_band & SP_RULE_RADIO_BAND_2G) {
		wifi_param.band.value[QCA_VDEV_BAND_2G] = SP_RULE_BAND_VALID;
	}

	if (wifi_metadata->radio_band & SP_RULE_RADIO_BAND_5G) {
		wifi_param.band.value[QCA_VDEV_BAND_5G] = SP_RULE_BAND_VALID;
	}

	if (wifi_metadata->radio_band & SP_RULE_RADIO_BAND_5GH) {
		wifi_param.band.value[QCA_VDEV_BAND_5GH] = SP_RULE_BAND_VALID;
	}

	if (wifi_metadata->radio_band & SP_RULE_RADIO_BAND_5GL) {
		wifi_param.band.value[QCA_VDEV_BAND_5GL] = SP_RULE_BAND_VALID;
	}

	if (wifi_metadata->radio_band & SP_RULE_RADIO_BAND_6G) {
		wifi_param.band.value[QCA_VDEV_BAND_6G] = SP_RULE_BAND_VALID;
	}

	wifi_param.band.flag = (wifi_metadata->band_mode == 1);
	memcpy(wifi_param.channel.value, wifi_metadata->radio_chan, SP_RULE_MAX_VDEV_PER_ML);
	wifi_param.channel.flag = (wifi_metadata->channel_mode == 1);

	/*
	 * Get bitmap for Radio bandwidth
	 * 	BANDWIDTH 20: BIT 1
	 * 	BANDWIDTH 40: BIT 2
	 * 	BANDWIDTH 80: BIT 3
	 * 	BANDWIDTH 160: BIT 4
	 * 	BANDWIDTH 80_80: BIT 5
	 */
	if (wifi_metadata->radio_bw & SP_RULE_RADIO_BANDWIDTH_20) {
		wifi_param.bw.value[QCA_VDEV_BAND_2G] = SP_RULE_BAND_VALID;
	}

	if (wifi_metadata->radio_bw & SP_RULE_RADIO_BANDWIDTH_40) {
		wifi_param.bw.value[QCA_VDEV_BAND_5G] = SP_RULE_BAND_VALID;
	}

	if (wifi_metadata->radio_bw & SP_RULE_RADIO_BANDWIDTH_80) {
		wifi_param.bw.value[QCA_VDEV_BAND_5GH] = SP_RULE_BAND_VALID;
	}

	if (wifi_metadata->radio_bw & SP_RULE_RADIO_BANDWIDTH_160) {
		wifi_param.bw.value[QCA_VDEV_BAND_5GL] = SP_RULE_BAND_VALID;
	}

	if (wifi_metadata->radio_bw & SP_RULE_RADIO_BANDWIDTH_80_80) {
		wifi_param.bw.value[QCA_VDEV_BAND_6G] = SP_RULE_BAND_VALID;
	}

	wifi_param.bw.flag = (wifi_metadata->bandwidth_mode == 1);
	return qca_sdwf_match_wifi_port_params(wifi_metadata->netdev, wifi_metadata->dest_mac, wifi_param.priority, &wifi_param);
}

/*
 * Register wifi callbacks with emesh-sp.
 */
static struct emesh_sp_wifi_sawf_callbacks wifi_plugin_callback = {
	.sawf_rule_query_callback =  qca_nss_wifi_plugins_emesh_sp_wlan_rule_query,
};

/*
 * TODO: Implement func for verify params
 */
/*
 * qca_wifi_plugins_emesh_sp_cb_register()
 * 	Registers the callback
 */
int qca_wifi_plugins_emesh_sp_cb_register(void)
{
	/*
	 * TODO:
	 * 	1.Register verify param callback
	 * 	2.Registration canbe failed, add checks for failure
	 */
	emesh_sp_wifi_plugin_query_wlan_rule_cb_register(&wifi_plugin_callback);
	qca_wifi_plugins_info("\nEmesh-sp wifi-plugin callback registered\n");
	return 0;
}

/*
 * qca_wifi_plugins_emesh_sp_cb_unregister()
 * 	Unregisters the callback
 */
void qca_wifi_plugins_emesh_sp_cb_unregister(void)
{
	/*
	 * TODO:Unregister for verify params callback
	 */
	emesh_sp_wifi_plugin_query_wlan_rule_cb_unregister();
	qca_wifi_plugins_info_always("\nEmesh-sp wifi-plugin callback unregisterd\n");
}
