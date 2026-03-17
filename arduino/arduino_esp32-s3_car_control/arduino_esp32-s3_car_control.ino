/*
 * author:    JP
 * date:      20260317
 * version:   0.1
 * hardware:  ESP32-S3-N16R8V
 * software:  plattform.io
 * links:
 *   - based on: https://RandomNerdTutorials.com/esp32-cam-projects-ebook/
 *   - https://github.com/mattsroufe/esp32_rc_cars/blob/main/web_control.h
 *   - https://randomnerdtutorials.com/esp32-dual-core-arduino-ide/
 *   - https://stackoverflow.com/questions/78874929/esp32-s3-delay-before-serial-printing-works
 *   - https://randomnerdtutorials.com/esp32-vs-code-platformio-spiffs/
 *   - https://github.com/espressif/arduino-esp32/issues/10792
 *   - https://randomnerdtutorials.com/esp32-cam-car-robot-web-server/
 *   - https://github.com/handledexception/platform-espressif32/tree/esp32-s3-devkitc-1-n16r8v/boards
 *   - https://randomnerdtutorials.com/vs-code-platformio-ide-esp32-esp8266-arduino/
 *   - https://www.reddit.com/r/esp32/comments/1h09gyy/how_to_configure_esp32_s3_n16r8_in_arduino_ide/
 * 
 * Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files.
 * The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.
 */

 /* ------------------------------------------------------------------- */
/* system includes */
#include "Arduino.h"
#include <WiFi.h>
#include "soc/soc.h"             // disable brownout problems
#include "soc/rtc_cntl_reg.h"    // disable brownout problems

/* custom extern includes */
#include "camera_config.h"
#include "webcontent_handler.h"
/* ------------------------------------------------------------------- */

/* ------------------------------------------------------------------- */
/* wifi settings, will create or connect to a wifi with given settings */
bool ap_wifi_mode = 1; /* 1: AP, 0: connect to local wifi */
const char* ssid = "esp32_car_1";
const char* password = "car12345678";

IPAddress esp32_IP_adr;
/* ------------------------------------------------------------------- */

/* ------------------------------------------------------------------- */
/*        callback funtions to fill with actions to perform ;)         */
void cmd_forward() {
    Serial.println("callback -> forward");
    
    /* TODO: motor forward */
}

void cmd_left() {
    Serial.println("callback -> left");
    
    /* TODO: motor left */  
}

void cmd_right() {
    Serial.println("callback -> right");
    
    /* TODO: motor right */  
}

void cmd_backward() {
    Serial.println("callback -> backward");
    
    /* TODO: motor backward */
}

void cmd_stop() {
    Serial.println("callback -> stop");
    
    /* TODO: motor stop */  
}

/* ------------------------------------------------------------------- */

void setup() {
    /* optional: WRITE_PERI_REG(RTC_CNTL_BROWN_OUT_REG, 0); for disabling the brownout detector */
    
    /* init serial communication */
    Serial.begin(115200);

    /* optionla startup delay, needed for platformio terminal to show up */
    delay(5000);
    Serial.println("init serial communication ... -> done.");

    /* init camera, settings are quality (0 ... 63), number of frame buffer (1/2), default is 50, 2 */
    bool cam_init_status = init_camera(40, 2);
    Serial.println("init camera ... -> ret_status: " + String(cam_init_status));

    /* pinout definitions */

    // TODO: motor pinout definition
    // TODO: motor pinout definition
    // TODO: motor pinout definition
    // TODO: motor pinout definition 

    Serial.println("init pinouts ... -> done");

    /* define callbacks to be execute if a cmd is received via the webcontent_handler or webpage */
    init_callback_functions(cmd_forward, cmd_left, cmd_right, cmd_backward, cmd_stop);
    Serial.println("init callback funtions ... -> done");

    /* Wi-Fi connection based on mode */
    if ( ap_wifi_mode == true ) {
        /* connect to Wi-Fi network with SSID and password */
          Serial.print("setting AP (Access Point) ... -> ");

          /* remove the password parameter, if you want the AP (Access Point) to be open */
          WiFi.softAP(ssid, password);

          Serial.println("done");
          Serial.println("AP created! can be accessed via ssid: " + String(ssid) + ", pwd: " + String(password));

          /* save wifi ip address */
          esp32_IP_adr = WiFi.softAPIP();
    } else {
          Serial.print("connect to wifi ");
          WiFi.begin(ssid, password);

          while (WiFi.status() != WL_CONNECTED) {
            delay(500);
            Serial.print(".");
          }

          Serial.println(" -> WiFi connected!");

          /* save wifi ip address */
          esp32_IP_adr = WiFi.localIP();
    }

    
    /* start streaming web server */
    if ( cam_init_status == true ) {
        Serial.print("camera stream ready -> go to: http://");
        Serial.println(esp32_IP_adr);

        /* start the camera server */
        start_camera_server();
    } else {
        Serial.print("Error: camera stream NOT ready!");
    }

    Serial.println();
}

void loop() {
    /* nothing to do */
}
