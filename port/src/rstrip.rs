//! The leaf `rstrip` (port/LEAVES.md): inih's `ini_rstrip`.
//!
//! The string of the input (the bytes before the first zero byte, all of them when there is none), with the white
//! space at its end removed. White space is the bytes 9 to 13 and 32.

fn is_space(byte: u8) -> bool {
    byte == 32 || (byte >= 9 && byte <= 13)
}

pub fn answer(input: &[u8], out: &mut [u8]) -> Result<usize, ()> {
    let mut end = 0usize;
    while end < input.len() && input[end] != 0 {
        end += 1;
    }
    while end > 0 && is_space(input[end - 1]) {
        end -= 1;
    }
    for i in 0..end {
        if let Some(slot) = out.get_mut(i) {
            *slot = input[i];
        }
    }
    Ok(end)
}
