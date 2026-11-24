#![no_std]

mod startup;

use core::panic::PanicInfo;

const RESET_CLEAR: usize = 0x4000_F000;
const RESET_DONE: usize = 0x4000_C008;
const GPIO17_CONTROL: usize = 0x4001_408C;
const GPIO21_CONTROL: usize = 0x4001_40AC;
const GPIO17_PAD: usize = 0x4001_C048;
const GPIO21_PAD: usize = 0x4001_C058;
const SIO_OUTPUT_ENABLE_SET: usize = 0xD000_0024;
const SIO_OUTPUT_SET: usize = 0xD000_0014;
const SIO_OUTPUT_CLEAR: usize = 0xD000_0018;
const TIMER_RAW_LOW: usize = 0x4005_4028;

const RESET_PADS_BANK0: u32 = 1 << 8;
const RESET_IO_BANK0: u32 = 1 << 5;
const RESET_TIMER: u32 = 1 << 21;
const GPIO17_MASK: u32 = 1 << 17;
const GPIO21_MASK: u32 = 1 << 21;

const GPIO_FUNCTION_SIO: u32 = 5;
const GPIO_PAD_ENABLED: u32 = 0x10;

const DELAY_MICROSECONDS: u32 = 500_000;

#[panic_handler]
fn panic(_info: &PanicInfo) -> ! {
    loop {}
}

unsafe fn read_reg(address: usize) -> u32 {
    unsafe { core::ptr::read_volatile(address as *const u32) }
}

unsafe fn write_reg(address: usize, value: u32) {
    unsafe { core::ptr::write_volatile(address as *mut u32, value) };
}

fn wait_microseconds(duration: u32) {
    let start = unsafe { read_reg(TIMER_RAW_LOW) };
    while unsafe { read_reg(TIMER_RAW_LOW) }.wrapping_sub(start) < duration {}
}

#[no_mangle]
pub extern "C" fn main() -> ! {
    unsafe {
        write_reg(RESET_CLEAR, RESET_TIMER);
        while read_reg(RESET_DONE) & RESET_TIMER == 0 {}

        let gpio_reset_mask = RESET_IO_BANK0 | RESET_PADS_BANK0;
        write_reg(RESET_CLEAR, gpio_reset_mask);
        while read_reg(RESET_DONE) & gpio_reset_mask != gpio_reset_mask {}

        write_reg(GPIO17_PAD, GPIO_PAD_ENABLED);
        write_reg(GPIO21_PAD, GPIO_PAD_ENABLED);
        write_reg(GPIO17_CONTROL, GPIO_FUNCTION_SIO);
        write_reg(GPIO21_CONTROL, GPIO_FUNCTION_SIO);

        write_reg(SIO_OUTPUT_CLEAR, GPIO17_MASK | GPIO21_MASK);
        write_reg(SIO_OUTPUT_ENABLE_SET, GPIO17_MASK | GPIO21_MASK);
    }

    loop {
        unsafe { write_reg(SIO_OUTPUT_SET, GPIO21_MASK) };
        wait_microseconds(DELAY_MICROSECONDS);
        unsafe { write_reg(SIO_OUTPUT_CLEAR, GPIO21_MASK) };
        unsafe { write_reg(SIO_OUTPUT_SET, GPIO17_MASK) };
        wait_microseconds(DELAY_MICROSECONDS);
        unsafe { write_reg(SIO_OUTPUT_CLEAR, GPIO17_MASK) };
    }
}