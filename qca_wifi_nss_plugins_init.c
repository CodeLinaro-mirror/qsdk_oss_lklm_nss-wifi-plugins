/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 * SPDX-License-Identifier: ISC
 */

/*
 * TODO :
 * 	ppe plugins is being removed.
 * 	ppeds_plugin code is commented.
 * 	Uncomment and merge once WLAN changes are available.
 */
#include <qca_wifi_nss_plugins.h>
#include <qca_wifi_nss_plugins_ecm.h>

/*
 * qca_wifi_plugin_init_module()
 *	QCA_WIFI_PLUGIN module init function
 */
int __init qca_wifi_plugin_init_module(void)
{
	int ret = 0;

	ret = qca_wifi_nss_plugins_emesh_register();
	if (ret) {
		qca_wifi_nss_plugins_info_always("EMESH callback registration failed\n");
		return ret;
	}

	ret = qca_wifi_nss_plugins_fse_cb_register();
	if (ret) {
		qca_wifi_nss_plugins_emesh_unregister();
		qca_wifi_nss_plugins_info_always("FSE callback registration failed\n");
		return ret;
	}

	ret = qca_wifi_nss_plugins_wifi_cb_register();
	if (ret) {
		qca_wifi_nss_plugins_emesh_unregister();
		qca_wifi_nss_plugins_fse_cb_unregister();
		qca_wifi_nss_plugins_info_always("WIFI callback registration failed\n");
		return ret;
	}

	qca_wifi_nss_plugins_info_always("QCA_WIFI_PLUGIN module loaded\n");
	return ret;
}

/*
 * qca_wifi_plugin_exit_module()
 *	QCA_WIFI_PLUGIN module exit function
 */
static void __exit qca_wifi_plugin_exit_module(void)
{
	qca_wifi_nss_plugins_emesh_unregister();
	qca_wifi_nss_plugins_fse_cb_unregister();
	qca_wifi_nss_plugins_wifi_cb_unregister();

	qca_wifi_nss_plugins_info_always("QCA_WIFI_PLUGIN unloaded\n");
}

module_init(qca_wifi_plugin_init_module);
module_exit(qca_wifi_plugin_exit_module);

MODULE_LICENSE("Dual BSD/GPL");
MODULE_DESCRIPTION("QCA_WIFI_PLUGIN module");
