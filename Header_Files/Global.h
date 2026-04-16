#pragma once
#include<iostream>
#include"./Core/clsUser.h"
clsUser CurrentUser = clsUser::Find("", "");
int CountFailedTries=3;
