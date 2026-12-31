use core::slice;

#[repr(C)]
pub struct Text {
    bytes: *const u8,
    len: usize,
}

impl Text {
    // All buffers belong to the launcher and live through the call.
    unsafe fn view(&self) -> &[u8] {
        if self.len == 0 { &[] } else { slice::from_raw_parts(self.bytes, self.len) }
    }
}

fn matches(text: &[u8], query: &[u8]) -> bool {
    query.split(u8::is_ascii_whitespace).filter(|word| !word.is_empty())
        .all(|word| text.windows(word.len()).any(|part| part == word))
}

// C++ normalizes names with the same Russian keyboard rules as the game.
// No allocations, stable order (route-local consists first).
#[no_mangle]
pub unsafe extern "C" fn undorts_filter(names: *const Text, count: usize, query: Text, result: *mut i32) -> usize {
    if count == 0 || count > i32::MAX as usize { return 0; }
    let query = query.view();
    let mut found = 0;
    for (i, name) in slice::from_raw_parts(names, count).iter().enumerate() {
        if query.is_empty() || matches(name.view(), query) {
            result.add(found).write(i as i32);
            found += 1;
        }
    }
    found
}

#[repr(C)]
pub struct Layout {
    pub rail: f32,
    pub row: f32,
    pub options: f32,
}

#[no_mangle]
pub extern "C" fn undorts_layout(width: f32, height: f32, icons: bool) -> Layout {
    let rail = if width >= 1220.0 || !icons { 218.0 } else { 68.0 };
    let row = ((height - 216.0) / 8.0).clamp(34.0, 46.0);
    let options = if width < 735.0 { width } else { (width * 0.46).clamp(380.0, 520.0) };
    Layout { rail, row, options }
}

#[test]
fn filters_cyrillic_and_numbers_in_either_order() {
    fn text(s: &str) -> Text { Text { bytes: s.as_ptr(), len: s.len() } }
    let names = [text("эп2к 031"), text("эп20 031"), text("эп2к 031 резерв")];
    let mut out = [-1; 3];
    for (query, expected) in [("031 эп2к", &[0,2][..]), ("", &[0,1,2]), ("   ", &[0,1,2]), ("вл", &[])] {
        let n = unsafe { undorts_filter(names.as_ptr(), names.len(), text(query), out.as_mut_ptr()) };
        assert_eq!(&out[..n], expected);
    }
}

#[test]
fn compact_layout() {
    assert_eq!(undorts_layout(1366.0, 720.0, true).rail, 218.0);
    assert_eq!(undorts_layout(1024.0, 600.0, true).rail, 68.0);
    assert_eq!(undorts_layout(540.0, 600.0, true).options, 540.0);
}
