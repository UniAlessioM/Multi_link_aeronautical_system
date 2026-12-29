#pragma once

#include <omnetpp.h>
using namespace omnetpp;
using namespace std;

#include "Packet.h"
#include <cmath>

class DataLink : public cSimpleModule{

protected:
    virtual void handleMessage(cMessage* msg);
};
