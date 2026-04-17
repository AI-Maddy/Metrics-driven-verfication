// ============================================================================
// SYSTEM: Avionics Navigation Stack
// MODULES USED:
//   - AltitudeFromPressure
//   - ARINC429Parser
//   - TMRVoter
//   - FlightModeAnnunciator
// PURPOSE:
//   - Demonstrates:
//       * Redundant sensor voting
//       * ARINC-429 data ingestion
//       * Altitude computation
//       * Flight mode transitions
// V&V FOCUS:
//   - Fault injection (one bad sensor)
//   - Transition matrix coverage
//   - Deterministic math
// ============================================================================

#pragma once
#include "AltitudeFromPressure.h"
#include "ARINC429Word.h"
#include "TMRVoter.h"
#include "FlightModeAnnunciator.h"

class NavStack {
    FlightModeAnnunciator fsm_;

public:
    float computeAltitude(float p1, float p2, float p3) {
        float p = TMRVoter::vote(p1, p2, p3);
        return AltitudeFromPressure::compute(p);
    }

    ARINC429Word parseWord(uint32_t w) {
        return ARINC429Parser::parse(w);
    }

    void engage() {
        fsm_.toStandby();
        fsm_.toCommand();
    }

    FlightMode mode() const { return fsm_.mode(); }
};
