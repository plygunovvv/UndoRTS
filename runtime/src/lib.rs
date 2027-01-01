//! Frame-critical code. No allocator, platform API, heap or Rust runtime.
#![cfg_attr(not(test), no_std)]

mod visibility;
mod launcher;
mod streaming;
mod pacing;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Quality {
    seconds: f32,
    frames: u32,
    pressure: u32,
    recovery: u32,
}

// Only for the low-distance preset. Require sustained load, and recover
// slowly to avoid oscillation when looking across a station.
#[no_mangle]
pub extern "C" fn undorts_frame_budget(state: &mut Quality, elapsed: f32) -> u32 {
    if elapsed > 0.0 && elapsed < 0.5 {
        state.seconds += elapsed;
        state.frames += 1;
        if state.seconds >= 0.75 {
            let frame = state.seconds / state.frames as f32;
            if frame > 0.023 {
                state.pressure = (state.pressure + 1).min(3);
                state.recovery = 0;
            } else if frame < 0.019 {
                state.recovery += 1;
                if state.recovery >= 3 {
                    state.pressure = state.pressure.saturating_sub(1);
                    state.recovery = 0;
                }
            } else {
                state.recovery = 0;
            }
            state.frames = 0;
            state.seconds = 0.0;
        }
    }
    state.pressure
}

#[test]
fn adapts_only_to_sustained_load() {
    let mut q = Quality::default();
    for _ in 0..10 { assert_eq!(undorts_frame_budget(&mut q, 1.0), 0); }
    for _ in 0..24 { undorts_frame_budget(&mut q, 0.14); }
    assert_eq!(q.pressure, 3);
    for _ in 0..150 { assert_eq!(undorts_frame_budget(&mut q, 0.02), 3); }
    for _ in 0..800 { undorts_frame_budget(&mut q, 0.01); }
    assert_eq!(q.pressure, 0);
}
