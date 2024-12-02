ccflags-y := -Wall -Werror
ccflags-y += -I$(obj)/include -I$(obj)/.. -I$(obj)/ecm_plugins/

ccflags-y += -DNSS_CLIENT_BUILD_ID="$(BUILD_ID)"
ccflags-y += -DQCA_WIFI_NSS_PLUGINS_DEBUG_LEVEL=4

qca-wifi-nss-plugins-objs := qca_wifi_nss_plugins_init.o

qca-wifi-nss-plugins-objs += ecm_plugins/qca_wifi_nss_plugins_emesh.o

qca-wifi-nss-plugins-objs += ecm_plugins/qca_wifi_nss_plugins_fse.o
qca-wifi-nss-plugins-objs += ecm_plugins/qca_wifi_nss_plugins_wifi_classifier.o

obj-m += qca-wifi-nss-plugins.o

