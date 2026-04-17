// ============================================================================
// MODULE: DICOMMetadata.h
// DOMAIN: Medical Imaging (DICOM)
// USE CASE:
//   - Extract minimal metadata from a simplified DICOM-like header.
// INDUSTRY EXAMPLES:
//   - CT/MRI/Ultrasound metadata parsing
//   - PACS ingestion
// PURPOSE:
//   - Demonstrates:
//       * Tag-value parsing
//       * Safe bounds checking
//       * Deterministic parsing
// V&V FOCUS:
//   - Malformed header tests
//   - Missing tag tests
// PITFALLS:
//   - Incorrect tag parsing
//   - Out-of-bounds reads
// ============================================================================

#pragma once
#include <string>
#include <vector>
#include <stdexcept>

struct DICOMMeta {
    std::string patientName;
    int width;
    int height;
};

class DICOMMetadata {
public:
    static DICOMMeta parse(const std::vector<uint8_t>& buf) {
        // Very simplified format:
        // [0..1] width (big endian)
        // [2..3] height
        // [4..]  patient name (null-terminated)

        if (buf.size() < 6)
            throw std::runtime_error("Header too small");

        int width = (buf[0] << 8) | buf[1];
        int height = (buf[2] << 8) | buf[3];

        std::string name;
        for (size_t i = 4; i < buf.size() && buf[i] != 0; ++i)
            name.push_back(static_cast<char>(buf[i]));

        return {name, width, height};
    }
};
