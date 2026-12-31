//! Four bits per batch for visible objects, four more for shadow-only
//! candidates. The caller reuses its own buffers and consumes indices in order.
#[repr(C)]
pub struct View {
    planes: [[f32; 4]; 6],
    eye: [f32; 3],
    far: f32,
    near: f32,
}

#[cfg(target_arch = "x86_64")]
use core::arch::x86_64::*;

// x86-64 always provides SSE2, including the older AMD APUs. Stop checking
// planes as soon as the last lane fails (except for potential shadow casters).
#[cfg(target_arch = "x86_64")]
#[inline]
unsafe fn four(v: &View, x: __m128, y: __m128, z: __m128, r: __m128) -> u8 {
    let square = |a| _mm_mul_ps(a, a);
    let dx2 = square(_mm_sub_ps(x, _mm_set1_ps(v.eye[0])));
    let dz2 = square(_mm_sub_ps(z, _mm_set1_ps(v.eye[2])));
    let limit = _mm_add_ps(_mm_set1_ps(v.far), r);
    let beyond = _mm_cmpgt_ps(_mm_add_ps(dx2, dz2), square(limit));
    let within = !_mm_movemask_ps(beyond) & 15;
    if within == 0 { return 0; }
    let negative_r = _mm_xor_ps(r, _mm_set1_ps(-0.0));
    let mut outside = beyond;
    for &[a,b,c,d] in &v.planes {
        let xy = _mm_add_ps(_mm_mul_ps(_mm_set1_ps(a), x), _mm_mul_ps(_mm_set1_ps(b), y));
        let xyz = _mm_add_ps(xy, _mm_mul_ps(_mm_set1_ps(c), z));
        outside = _mm_or_ps(outside, _mm_cmplt_ps(_mm_add_ps(xyz, _mm_set1_ps(d)), negative_r));
        if _mm_movemask_ps(outside) == 15 { break; }
    }
    let visible = !_mm_movemask_ps(outside) & 15;
    if v.near <= 0.0 || visible == within { return visible as u8; }
    let dy2 = square(_mm_sub_ps(y, _mm_set1_ps(v.eye[1])));
    let distance = _mm_sqrt_ps(_mm_add_ps(_mm_add_ps(dx2, dy2), dz2));
    let near = _mm_movemask_ps(_mm_cmplt_ps(_mm_sub_ps(distance, r), _mm_set1_ps(v.near)));
    (visible | ((near & within & !visible) << 4)) as u8
}

// Safety: x, y, z, radius each contain count floats. The disjoint result
// has room for ceil(count / 4) bytes. C++ supplies at most 4096 per call.
#[no_mangle]
pub unsafe extern "C" fn undorts_visibility(v: &View, x: *const f32, y: *const f32, z: *const f32,
                                             radius: *const f32, count: usize, masks: *mut u8) {
    let mut i = 0;
    #[cfg(target_arch = "x86_64")]
    while i + 4 <= count {
        let load = |p: *const f32| _mm_loadu_ps(p.add(i));
        masks.add(i / 4).write(four(v, load(x), load(y), load(z), load(radius)));
        i += 4;
    }
    while i < count {
        let result = masks.add(i / 4);
        if i % 4 == 0 { result.write(0); }
        let (x, y, z, r) = (*x.add(i), *y.add(i), *z.add(i), *radius.add(i));
        let dx = x - v.eye[0];
        let dz = z - v.eye[2];
        let limit = v.far + r;
        if dx*dx + dz*dz <= limit*limit {
            let bit = 1u8 << (i % 4);
            if v.planes.iter().all(|&[a,b,c,d]| a*x + b*y + c*z + d >= -r) {
                *result |= bit;
            } else if v.near > 0.0 {
                let dy = y - v.eye[1];
                // The scalar remainder uses the same sqrt order as GLM.
                #[cfg(target_arch = "x86_64")]
                let distance = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(dx*dx + dy*dy + dz*dz)));
                #[cfg(not(target_arch = "x86_64"))]
                let distance = {
                    extern "C" { fn sqrtf(x: f32) -> f32; }
                    sqrtf(dx*dx + dy*dy + dz*dz)
                };
                if distance - r < v.near { *result |= bit << 4; }
            }
        }
        i += 1;
    }
}

#[test]
fn distance_frustum_shadows_and_tail() {
    let mut v = View { planes: [[1.0,0.0,0.0,0.0];6], eye: [0.0;3], far: 10.0, near: 4.0 };
    let x = [-3.0, -6.0, 11.0, 11.1, -3.0, 2.0, 12.0];
    let zero = [0.0;7];
    let r = [1.0;7];
    let mut out = [255;2];
    let mut visit = |v: &View| {
        unsafe { undorts_visibility(v,x.as_ptr(),zero.as_ptr(),zero.as_ptr(),r.as_ptr(),7,out.as_mut_ptr()); }
        out
    };
    assert_eq!(visit(&v), [0x14,0x12]);
    v.near = 0.0;
    assert_eq!(visit(&v), [4,2]);
}
