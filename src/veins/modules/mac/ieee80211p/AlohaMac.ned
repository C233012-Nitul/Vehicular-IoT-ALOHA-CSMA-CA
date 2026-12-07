package org.car2x.veins.modules.mac.ieee80211p;

import org.car2x.veins.base.modules.BaseMacLayer;

simple AlohaMac extends BaseMacLayer
{
    parameters:
        double txPower @unit(mW) = default(20mW);
        double bitrate @unit(bps) = default(6Mbps);

    @class(veins::AlohaMac);
}