OLYMPUS_PKTSTAT_TEST_VERSION = 1.0
OLYMPUS_PKTSTAT_TEST_SITE = $(BR2_EXTERNAL_OLYMPUS_ROUTER_PATH)/package/olympus-pktstat-test/src
OLYMPUS_PKTSTAT_TEST_SITE_METHOD = local

define OLYMPUS_PKTSTAT_TEST_BUILD_CMDS
	$(TARGET_CC) $(TARGET_CFLAGS) $(@D)/test_pktstat.c -o $(@D)/test_pktstat
endef

define OLYMPUS_PKTSTAT_TEST_INSTALL_TARGET_CMDS
	$(INSTALL) -D -m 0755 $(@D)/test_pktstat $(TARGET_DIR)/usr/bin/test_pktstat
endef

$(eval $(generic-package))
