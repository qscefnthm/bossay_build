/*
 * Copyright (c) 2020 Nanjing Xiaoxiongpai Intelligent Technology Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef __play_H__
#define __play_H__

#include <stdint.h>
#include <string.h>

/***************************************************************
* 名		称: GasStatus_ENUM
* 说    明：枚举状态结构体
***************************************************************/
typedef enum {
    OFF = 0,
    ON
} SwitchStatus;


void BoardInit(void);
int PLAYControl(char* cmdData);



//void PLAYControl(string* cmdData);
// PLAYControl((string*)PLAYdata,(string*)PAUSEdata,(string*)LASTSongdata,(string*)NEXTSongdata,(string*)Volume_UPdata,(string*)Volume_DOWNdata);

// void PLAY(void);
// void PAUSE(void);
// void LASTSong(void);
// void NEXTSong(void);
// void Volume_UP(void);
// void Volume_DOWN(void);


#endif /* __play_H__ */

