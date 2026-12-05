idf_component_register(
    SRCS led_board.cpp led_logic.c led_ui.cpp led_web_app.c
    INCLUDE_DIRS include
    EMBED_TXTFILES web_ui.html
    REQUIRES eh_agent esp_http_server m5stack__m5gfx
    PRIV_REQUIRES esp_event esp_netif esp_timer json nvs_flash m5stack__m5unified)
