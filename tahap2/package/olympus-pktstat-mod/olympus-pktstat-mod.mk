OLYMPUS_PKTSTAT_MOD_VERSION = 1.0
OLYMPUS_PKTSTAT_MOD_SITE = $(BR2_EXTERNAL_OLYMPUS_ROUTER_PATH)/package/olympus-pktstat-mod/src
OLYMPUS_PKTSTAT_MOD_SITE_METHOD = local

$(eval $(kernel-module))
$(eval $(generic-package))
