#include <stdio.h>
#include "esp_cam_sensor.h"
#include "esp_video.h"

void app_main(void)
{
    printf("## Hello from MirrorMirror\n");
     // 1) Init MIPI-CSI + sensor (SC202CS / SC2356)
    esp_cam_sensor_config_t s_cfg = {
        .bus_type = CAM_BUS_MIPI_CSI,
        .mipi_csi = {
            .lane_num = 2,
            .clk_hz = 400000000,   // depends on your pixel clock target
            // Tab5 board pins/timing are pre-wired; no GPIOs to set here
        },
        .sensor_model = CAM_SENSOR_SC202CS, // SC2356 alias
        .resolution = { .width = 1600, .height = 1200 }, // UXGA
        .fps = 30,
        .format = PIXFORMAT_RGB565, // or RAW8/RAW10; many pipelines use RAW→ISP
    };

    cam_sensor_handle_t sensor;
    ESP_ERROR_CHECK(esp_cam_sensor_new(&s_cfg, &sensor));

    // 2) Create video pipeline node(s)
    video_src_handle_t src = NULL;
    video_sink_handle_t sink = NULL; // e.g., LCD preview, encoder, or buffers
    // esp_video_* helpers wire the sensor -> sink

    // 3) Start stream
    ESP_ERROR_CHECK(esp_video_start(src));
    // Grab frames or rely on callback to display/encode

}