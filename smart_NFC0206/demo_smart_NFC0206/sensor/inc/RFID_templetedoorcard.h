#ifndef __DOORCARD__
#define __DOORCARD__

#pragma pack(1)
typedef struct studentmessage
{
    char studenktid[10];
    struct studentmessage *next;
}studentmessage;
#pragma pack()

char *studentnum = "2015412270";
studentmessage *studentmessagesort(studentmessage *head);
studentmessage *mergesortlist(studentmessage *L1,studentmessage *L2);
#endif