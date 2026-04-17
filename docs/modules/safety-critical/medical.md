---
title: Medical
icon: material/hospital-box
tags: [Medical, IEC62304]
---

# :hospital: Medical Device Software — IEC 62304

<div class="standards-row">
<span class="std-chip std-iec62304">IEC 62304 Class C</span>
</div>

---

## :jigsaw: Modules

| Module | Modality | Key Test Obligation |
|--------|----------|-------------------|
| `ForwardProjection` | CT | Ray-sum ≈ analytical ± 1e-4 |
| `DICOM/Metadata` | All | Tag mapping, mandatory tag error |
| `KSpaceFilter` | MRI | DC pass-through, stop-band ≥ 40 dB |
| `EnvelopeDetector` | Ultrasound | Hilbert magnitude non-negative |
| `ImagingPipeline` | CT/MRI | End-to-end numerical accuracy |

---

## :test_tube: Numerical Accuracy Tests

=== "Forward Projection"
    ```cpp
    // Place unit voxel at origin; project; compare to analytical ray-sum
    auto sinogram = project(unitPhantom());
    EXPECT_NEAR(sinogram[center_bin], analyticalRaySum(0,0), 1e-4);
    ```

=== "K-Space Filter"
    ```cpp
    // DC component must pass through unchanged
    auto dc = kSpaceFilter(singleDCSpike());
    EXPECT_NEAR(dc[0], 1.0, 1e-6);

    // Nyquist frequency must be attenuated ≥ 40 dB
    auto nyq = kSpaceFilter(nyquistTone());
    EXPECT_LT(powerRatio(nyq, nyquistTone()), 1e-4);
    ```
