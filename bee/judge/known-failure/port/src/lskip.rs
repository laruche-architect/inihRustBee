//! A KNOWN FAILURE, for the project's judge check: a wrong `lskip`, which skips the white space as the original does
//! and then loses the last byte. The judge must refuse it for its answers (never a longer answer than the right one,
//! so that the reason is always the same). It is no part of the port.

pub fn answer(input: &[u8], out: &mut [u8]) -> Result<usize, ()> {
    let length = input.iter().position(|&b| b == 0).unwrap_or(input.len());
    let text = &input[..length];
    let start = text.iter().position(|&b| !(b == 32 || (9..=13).contains(&b))).unwrap_or(text.len());
    let rest = &text[start..];
    let kept = rest.len().saturating_sub(1);
    out[..kept].copy_from_slice(&rest[..kept]);
    Ok(kept)
}
