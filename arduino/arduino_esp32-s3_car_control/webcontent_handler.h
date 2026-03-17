#ifndef WEBCONTENT_HANDLER_H
#define WEBCONTENT_HANDLER_H

#include "Arduino.h"
#include "esp_camera.h"
#include "esp_timer.h"
#include "img_converters.h"
#include "fb_gfx.h"
#include "esp_http_server.h"

#include "webpage.h"

#define PART_BOUNDARY "123456789000000000000987654321"

/* */
typedef void (*void_func_ptr)();

void init_callback_functions(void_func_ptr func_ptr_1, void_func_ptr func_ptr_2, void_func_ptr func_ptr_3, void_func_ptr func_ptr_4, void_func_ptr func_ptr_5);


esp_err_t index_handler(httpd_req_t *req);

esp_err_t cmd_handler(httpd_req_t *req);

esp_err_t stream_handler(httpd_req_t *req);

void start_camera_server();


#endif