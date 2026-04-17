# ForwardProjection — Test Cases

## What is tested
CT forward-projection operator: transforms 3-D voxel volume to 2-D detector sinogram.

## Why required
IEC 62304 Class C requires numerical verification of every image-reconstruction
operator to prevent diagnostic errors.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-MED-FP-01 | Single-point phantom projects to expected sinogram value | Numerical accuracy | Place unit voxel at origin; project; compare to analytical ray-sum ± 1e-4 |
| TC-MED-FP-02 | Zero phantom produces zero sinogram | Linearity | All-zero volume; assert all detector bins == 0.0 |
| TC-MED-FP-03 | Projection is non-negative for non-negative volume | Physical constraint | Random non-negative phantom; assert all sinogram values ≥ 0 |
| TC-MED-FP-04 | Back-projection of forward-projection approximates original | Roundtrip | `backProject(forwardProject(vol))` correlates ≥ 0.99 with `vol` |
