//! A KNOWN FAILURE, for the project's judge check: a wrong `lskip`, which skips spaces alone, where the original
//! skips every white space byte. The judge must refuse it. It is no part of the port.

pub fn answer(input: &[u8], out: &mut [u8]) -> Result<usize, ()> {
    let length = input.iter().position(|&b| b == 0).unwrap_or(input.len());
    let text = &input[..length];
    let start = text.iter().position(|&b| b != b' ').unwrap_or(text.len());
    let rest = &text[start..];
    out[..rest.len()].copy_from_slice(rest);
    Ok(rest.len())
}
