// ============================================================================
// SYSTEM: Medical Imaging Pipeline
// MODULES USED:
//   - CTForwardProjection
//   - KSpaceFilter
//   - EnvelopeDetector
//   - DICOMMetadata
// PURPOSE:
//   - Demonstrates a multi-stage imaging pipeline:
//       * Parse metadata
//       * Filter k-space
//       * Compute projections
//       * Extract ultrasound envelope
// V&V FOCUS:
//   - Deterministic math
//   - Boundary tests
//   - Fault injection (bad metadata)
// ============================================================================

#pragma once
#include "CTForwardProjection.h"
#include "KSpaceFilter.h"
#include "EnvelopeDetector.h"
#include "DICOMMetadata.h"

class ImagingPipeline {
public:
    DICOMMeta parseMeta(const std::vector<uint8_t>& buf) {
        return DICOMMetadata::parse(buf);
    }

    void filterKSpace(std::vector<std::vector<float>>& k, float cutoff) {
        KSpaceFilter::lowPass(k, cutoff);
    }

    float project(const std::vector<std::vector<float>>& img) {
        return CTForwardProjection::project(img, 0, 0, 1, 0, img[0].size());
    }

    std::vector<float> envelope(const std::vector<float>& rf) {
        return EnvelopeDetector::envelope(rf);
    }
};
