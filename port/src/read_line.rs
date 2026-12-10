//! The leaf `read_line` (port/LEAVES.md): inih's `ini_reader_string`, called until it returns NULL.
//!
//! The input is a byte `num`, then the data. Each call copies at most `num - 1` bytes of what is left, stopping after
//! a line feed (kept), and answers the count of bytes copied (2 bytes, little-endian) then those bytes. A call with
//! no data left, or with `num` under 2, returns NULL: the answer ends there.

fn put(out: &mut [u8], at: usize, byte: u8) {
    if let Some(slot) = out.get_mut(at) {
        *slot = byte;
    }
}

pub fn answer(input: &[u8], out: &mut [u8]) -> Result<usize, ()> {
    let (num, data) = match input.split_first() {
        Some((first, rest)) => (*first as usize, rest),
        None => (0usize, input),
    };
    let mut pos = 0usize;
    let mut written = 0usize;
    while num >= 2 && pos < data.len() {
        let start = pos;
        let mut room = num;
        while room > 1 && pos < data.len() {
            let c = data[pos];
            pos += 1;
            if c == 10 {
                break;
            }
            room -= 1;
        }
        let taken = pos - start;
        put(out, written, (taken & 255) as u8);
        put(out, written + 1, (taken >> 8) as u8);
        written += 2;
        for i in start..pos {
            put(out, written, data[i]);
            written += 1;
        }
    }
    Ok(written)
}
