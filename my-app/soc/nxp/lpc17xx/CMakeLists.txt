if(CONFIG_SOC_LPC1768)
    set(SOC_LINKER_SCRIPT ${ZEPHYR_BASE}/include/zephyr/arch/arm/cortex_m/scripts/linker.ld CACHE INTERNAL "")
endif()

zephyr_library()
zephyr_library_sources(soc.c)