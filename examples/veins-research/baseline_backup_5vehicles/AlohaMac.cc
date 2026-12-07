
#include "veins/modules/messages/BaseFrame1609_4_m.h"
#include "veins/modules/mac/ieee80211p/AlohaMac.h"
#include "veins/modules/messages/Mac80211Pkt_m.h"
#include "veins/modules/utility/MacToPhyControlInfo11p.h"
#include "veins/modules/utility/Consts80211p.h"
#include "veins/base/utils/FindModule.h"

namespace veins {

Define_Module(AlohaMac);

void AlohaMac::initialize(int stage)
{
    BaseMacLayer::initialize(stage);

    if (stage == 0) {

        phy80211p =
            FindModule<Mac80211pToPhy11pInterface*>::findSubModule(
                getParentModule());

        ASSERT(phy80211p);

        txPower_mW = par("txPower").doubleValue();

        channel = Channel::cch;
        mcs = MCS::ofdm_qpsk_r_1_2;

        // Packet counters
        sentPackets = 0;
        receivedPackets = 0;

        // PHY error counters
        collisionPackets = 0;
        receptionWhileSending = 0;
        bitErrorPackets = 0;
    }
}

void AlohaMac::handleUpperMsg(cMessage* msg)
{
    BaseFrame1609_4* wsm =
        check_and_cast<BaseFrame1609_4*>(msg);

    Mac80211Pkt* frame = new Mac80211Pkt(
        wsm->getName(), wsm->getKind()
    );

    // Set destination address
    if (wsm->getRecipientAddress() != LAddress::L2BROADCAST()) {
        frame->setDestAddr(wsm->getRecipientAddress());
    }
    else {
        frame->setDestAddr(LAddress::L2BROADCAST());
    }

    // Set source address
    frame->setSrcAddr(myMacAddr);

    // Encapsulate the application packet
    frame->encapsulate(wsm);

    // Transmit using ALOHA
    sendFrame(frame);
}

void AlohaMac::sendFrame(Mac80211Pkt* frame)
{
    phy->setRadioState(Radio::TX);

    simtime_t delay = RADIODELAY_11P;
    delay = std::max(delay, RADIODELAY_11P);

    auto controlInfo = new MacToPhyControlInfo11p(
        channel, mcs, txPower_mW
    );

    frame->setControlInfo(controlInfo);

    check_and_cast<MacToPhyControlInfo11p*>(
        frame->getControlInfo()
    );

    sendDelayed(frame, delay, lowerLayerOut);

    sentPackets++;
}

void AlohaMac::handleLowerMsg(cMessage* msg)
{
    auto frame = check_and_cast<Mac80211Pkt*>(msg);

    cPacket* packet = decapsMsg(frame);

    if (packet) {
        receivedPackets++;
        sendUp(packet);
    }
}

void AlohaMac::handleLowerControl(cMessage* msg)
{
    // Count PHY reception errors separately
    switch (msg->getKind()) {

        case Decider80211p::COLLISION:
            collisionPackets++;
            break;

        case Decider80211p::RECWHILESEND:
            receptionWhileSending++;
            break;

        case Decider80211p::BITERROR:
            bitErrorPackets++;
            break;

        default:
            BaseMacLayer::handleLowerControl(msg);
            return;
    }

    // Delete handled control message
    delete msg;
}

void AlohaMac::finish()
{
    BaseMacLayer::finish();

    // Packet statistics
    recordScalar("AlohaSentPackets", sentPackets);
    recordScalar("AlohaReceivedPackets", receivedPackets);

    // PHY error statistics
    recordScalar("AlohaCollisionPackets", collisionPackets);
    recordScalar("AlohaReceptionWhileSending", receptionWhileSending);
    recordScalar("AlohaBitErrorPackets", bitErrorPackets);
}

} // namespace veins
