#pragma once

#include "Logica.h"

namespace LogicaSimulation{

Define_Module(Logica);

void Logica::initialize(){}


void Logica::handleMessage(cMessage* msg){

    int aircraftId = msg->getArrivalGate()->getIndex();
    EV_INFO << "ricevuto messaggio da aereo: " << aircraftId << endl;

    int targetChannel = ...; // calcolato 
    send(msg, "channelOut", targetChannel);
}

}
