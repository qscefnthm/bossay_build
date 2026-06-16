/*
 * Copyright (C) 2023 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef HiSPARK_WIFI_IoT_SSL_VER_H
#define HiSPARK_WIFI_IoT_SSL_VER_H

typedef enum {
    OFF = 0,
    ON
} Status;

typedef  struct 
{
    unsigned char start_flag;
    unsigned char time;

    unsigned char low;
    unsigned char middle;
    unsigned char hight;
}Oven_Params;

void IoT_SSL_VER_Init(void);
void RedLightStatusSet(Status status);
void YellowLightStatusSet(Status status);
void GreenLightStatusSet(Status status);
void BeepStatusSet(Status status);

#endif