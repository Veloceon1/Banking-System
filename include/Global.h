#pragma once
#include <iostream>
#include "clsUser.h"
clsUser CurrentUser = clsUser::Find("", "");

const string ClientDataFileName = "Clients.txt";
const string UserDataFileName = "Users.txt";
const string FieldSeparator = "#//#";
