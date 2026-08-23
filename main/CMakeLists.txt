<<<<<<< HEAD
set(srcs "esp_hid_device_main.c"
         "esp_hid_gap.c"
         "ultrasonic.c")
set(include_dirs ".")

idf_component_register(SRCS "${srcs}"
                       INCLUDE_DIRS "${include_dirs}"
                       REQUIRES esp_hid
                       PRIV_REQUIRES nvs_flash)
=======
idf_component_register(SRCS "main.c"
                    "ultrasonic.c"
                    INCLUDE_DIRS ".")
>>>>>>> 23ea1a84 (Initial commit, sensor working)
