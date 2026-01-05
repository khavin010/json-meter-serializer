#include <stdio.h>
#include "serializer.h"

int main() {
    char json_buffer[1024];

    GatewayData gateway = {
        .gatewayId = "gateway_1234",
        .date = "1970-01-01",
        .deviceType = "stromleser",
        .interval_minutes = 15,
        .total_readings = 1,
        .device_count = 1,
        .devices = {
            {
                .media = "water",
                .meter = "waterstarm",
                .deviceId = "stromleser_50898527",
                .unit = "m3",
                .data_count = 1,
                .data = {
                    {
                        .timestamp = "1970-01-01 00:00",
                        .meter_datetime = "1970-01-01 00:00",
                        .total_m3 = 107.752,
                        .status = "OK"
                    }
                }
            }
        }
    };

    int result = serialize_to_json(&gateway, json_buffer, sizeof(json_buffer));

    if (result < 0) {
        printf("Error: buffer too small\n");
        return 1;
    }

    printf("%s\n", json_buffer);
    return 0;
}
