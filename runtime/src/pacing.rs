//! Rolling 99th percentile over the last 240 frames. A fixed-size histogram
//! avoids sorting and allocating during play. The final bucket is overflow.
#[repr(C)]
pub struct Pacing {
    samples: [u16; 240],
    bins: [u16; 1001],
    next: u16,
    count: u16,
}

#[no_mangle]
pub extern "C" fn undorts_pacing_add(history: &mut Pacing, seconds: f64) {
    if !seconds.is_finite() || seconds <= 0.0 { return; }
    let slot = (history.next as usize) % 240;
    if history.count >= 240 {
        let old = history.samples[slot].min(1000) as usize;
        history.bins[old] = history.bins[old].saturating_sub(1);
    } else {
        history.count += 1;
    }
    let bucket = ((seconds * 1000.0 + 0.5) as usize).clamp(1,1000);
    history.samples[slot] = bucket as u16;
    history.bins[bucket] += 1;
    history.next = ((slot+1) % 240) as u16;
}

#[no_mangle]
pub extern "C" fn undorts_pacing_p99(history: &Pacing) -> u32 {
    if history.count < 100 { return 0; }
    let mut left = (history.count as u32 * 99 + 99) / 100;
    for (i,&n) in history.bins.iter().enumerate() {
        if n as u32 >= left { return i as u32; }
        left -= n as u32;
    }
    0
}

#[test]
fn ignores_warmup_and_evicts_old_spikes() {
    let mut h = Pacing { samples: [0;240], bins: [0;1001], next: 0, count: 0 };
    for _ in 0..98 { undorts_pacing_add(&mut h, 0.020); }
    assert_eq!(undorts_pacing_p99(&h),0);
    for _ in 0..2 { undorts_pacing_add(&mut h,0.120); }
    assert_eq!(undorts_pacing_p99(&h),120);
    for _ in 0..240 { undorts_pacing_add(&mut h,0.016); }
    assert_eq!(undorts_pacing_p99(&h),16);
}
