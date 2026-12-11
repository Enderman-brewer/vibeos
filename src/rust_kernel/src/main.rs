#![no_std]
#![no_main]

use core::panic::PanicInfo;

#[no_mangle]
pub extern "C" fn main() -> ! {
    // VGA text mode buffer
    let vga_buffer = 0xb8000 as *mut core::fmt::Arguments;

    // Write "Hello from Rust!" to screen
    unsafe {
        core::fmt::write(vga_buffer, core::fmt::Arguments::new(
            core::fmt::ArgumentV1::new()
        ));
    }

    loop {}
}

#[panic_handler]
fn panic(_info: &PanicInfo) -> ! {
    loop {}
}