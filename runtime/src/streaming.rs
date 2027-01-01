//! Order tile model requests and defer distant, static decorations.
//! Positions are double-precision route coordinates, independent of the
//! floating render origin. A shared mesh is requested at its nearest use.

#[repr(C)]
pub struct Placement {
    x: f64,
    z: f64,
    shape: u32, // tile-local, one-based. Zero means no mesh.
    kind: u32,  // 0: decorative, 1: always load, 2: railway equipment
}

#[repr(C)]
#[derive(Default, Clone, Copy)]
pub struct Demand {
    x0: f64,
    x1: f64,
    z0: f64,
    z1: f64,
    nearest: f64,
    first: u32,
    flags: u32,
}

const PRESENT: u32 = 1;
const ESSENTIAL: u32 = 2;
const IMMEDIATE: u32 = 4;
const BAND: f64 = 256.0;

fn band(distance2: f64) -> u32 {
    // Match floor(distance / 256) without sqrt or a float-to-int overflow.
    let (mut lo, mut hi) = (0, 64);
    while lo + 1 < hi {
        let mid = (lo + hi) / 2;
        let edge = (mid as f64) * BAND;
        if distance2 >= edge * edge { lo = mid; } else { hi = mid; }
    }
    lo
}

impl Demand {
    fn add(&mut self, p: &Placement, eye_x: f64, eye_z: f64, index: u32) {
        let dx = p.x - eye_x;
        let dz = p.z - eye_z;
        let d2 = dx*dx + dz*dz;
        let essential = p.kind == 2;
        if self.flags == 0 {
            self.x0 = p.x;
            self.z0 = p.z;
            self.x1 = p.x;
            self.z1 = p.z;
            self.nearest = d2;
            self.first = index;
        } else {
            self.x0 = self.x0.min(p.x);
            self.x1 = self.x1.max(p.x);
            self.z0 = self.z0.min(p.z);
            self.z1 = self.z1.max(p.z);
            let was_essential = self.flags & ESSENTIAL != 0;
            if (essential && !was_essential) || (essential == was_essential && d2 < self.nearest) {
                if !was_essential && essential || band(d2) < band(self.nearest) { self.first = index; }
                self.nearest = d2;
            }
        }
        self.flags |= PRESENT;
        if essential { self.flags |= ESSENTIAL; }
        if p.kind != 0 { self.flags |= IMMEDIATE; }
    }
}

// Buffers must be disjoint, with the indicated lengths. The caller zeroes
// the demands once per tile. The input may include non-model placements.
#[no_mangle]
pub unsafe extern "C" fn undorts_tile_demand(placements: *const Placement, count: usize,
        demands: *mut Demand, shapes: usize, eye_x: f64, eye_z: f64) {
    for index in 0..count {
        let p = &*placements.add(index);
        if p.shape == 0 || p.shape as usize > shapes { continue; }
        (*demands.add(p.shape as usize - 1)).add(p, eye_x, eye_z, index as u32);
    }
}

// A negative rank means wait. Never delay a shared mesh if one placement
// is essential. The bounding rectangle errs towards early loading.
#[no_mangle]
pub extern "C" fn undorts_model_rank(d: &Demand, x: f64, z: f64, reach: f64, revisit: bool) -> i32 {
    let dx = (d.x0 - x).max(x - d.x1).max(0.0);
    let dz = (d.z0 - z).max(z - d.z1).max(0.0);
    let closest = dx*dx + dz*dz;
    if reach > 0.0 && d.flags & IMMEDIATE == 0 && closest > reach * reach { return -1; }
    let distance = if revisit { closest } else { d.nearest };
    let base = if d.flags & ESSENTIAL != 0 { 0 } else { 64 };
    base + band(distance) as i32
}

#[test]
fn shared_models_and_revisits() {
    let p = |x,kind| Placement { x, z: 0.0, shape: 1, kind };
    let mut d = Demand::default();
    d.add(&p(3000.0,0),0.0,0.0,0);
    assert_eq!(undorts_model_rank(&d,0.0,0.0,1300.0,false), -1);
    assert_eq!(undorts_model_rank(&d,2999.0,0.0,1300.0,true), 64);
    assert!(undorts_model_rank(&d,0.0,0.0,0.0,true) >= 0);
    d.add(&p(512.0,0),0.0,0.0,1);
    assert_eq!(undorts_model_rank(&d,0.0,0.0,1300.0,false), 66);
    d.add(&p(2304.0,2),0.0,0.0,2);
    assert_eq!(undorts_model_rank(&d,0.0,0.0,1300.0,false), 9);
    assert_eq!(d.first,2);
}

#[test]
fn critical_models_and_invalid_indices() {
    let p = |shape,kind| Placement { x: -8192.0, z: 0.0, shape, kind };
    let mut d = [Demand::default(); 2];
    let input = [p(0,0), p(3,0), p(1,1), p(2,2)];
    unsafe { undorts_tile_demand(input.as_ptr(),input.len(),d.as_mut_ptr(),d.len(),0.0,0.0); }
    assert_eq!(undorts_model_rank(&d[0],0.0,0.0,1000.0,false),96);
    assert_eq!(undorts_model_rank(&d[1],0.0,0.0,1000.0,false),32);
    assert_eq!(band(255.99 * 255.99),0);
    assert_eq!(band(256.0 * 256.0),1);
    assert_eq!(band(1e30),63);
}

#[repr(C)]
pub struct Limits {
    world: u32,
    train: u32,
    makers: u32,
}

// Independent of user CPU thread limits. Apply these as ceilings, never
// increase the number of workers chosen by the system. Keep draining uploads
// even while decoding is paused, otherwise the queue could never recover.
#[no_mangle]
pub extern "C" fn undorts_load_limits(queued_bytes: u64, playing: bool, pressure: u32) -> Limits {
    const MIB: u64 = 1024 * 1024;
    let busy = playing && pressure >= 2;
    let full = queued_bytes >= (if busy { 64 } else { 128 }) * MIB;
    let world = if full { 0 } else if busy { 1 } else if playing { 2 } else { 3 };
    let train = if full { 0 } else if playing || queued_bytes >= 64 * MIB { 1 } else { 2 };
    Limits { world, train, makers: if playing { 1 } else { 2 } }
}

#[test]
fn pressure_caps_decode_but_not_upload() {
    let cold = undorts_load_limits(0, false, 0);
    assert_eq!((cold.world,cold.train,cold.makers),(3,2,2));
    let full = undorts_load_limits(128 << 20, false, 0);
    assert_eq!((full.world,full.train,full.makers),(0,0,2));
    let busy = undorts_load_limits(64 << 20, true, 3);
    assert_eq!((busy.world,busy.train,busy.makers),(0,0,1));
    let clear = undorts_load_limits(0,true,3);
    assert_eq!((clear.world,clear.train,clear.makers),(1,1,1));
}
