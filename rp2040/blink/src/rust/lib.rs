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
const SIO_OUTPUT_XOR: usize = 0xD000_001C;
const TIMER_RAW_LOW: usize = 0x4005_4028;
const TIMER_ALARM0: usize = 0x4005_4010;
const TIMER_INTERRUPT_STATUS: usize = 0x4005_4034;
const TIMER_INTERRUPT_ENABLE: usize = 0x4005_4038;
const NVIC_INTERRUPT_SET_ENABLE: usize = 0xE000_E100;
const NVIC_INTERRUPT_CLEAR_PENDING: usize = 0xE000_E280;

const RESET_PADS_BANK0: u32 = 1 << 8;
const RESET_IO_BANK0: u32 = 1 << 5;
const RESET_TIMER: u32 = 1 << 21;
const GPIO17_MASK: u32 = 1 << 17;
const GPIO21_MASK: u32 = 1 << 21;
const TIMER_ALARM0_IRQ_MASK: u32 = 1;
const NVIC_TIMER_IRQ_0_MASK: u32 = 1;

const GPIO_FUNCTION_SIO: u32 = 5;
const GPIO_PAD_ENABLED: u32 = 0x10;

const BLINK_INTERVAL_US: u32 = 500_000;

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

extern "C" fn timer_irq_0_handler() {
    unsafe {
        if read_reg(TIMER_INTERRUPT_STATUS) & TIMER_ALARM0_IRQ_MASK != 0 {
            write_reg(TIMER_INTERRUPT_STATUS, TIMER_ALARM0_IRQ_MASK);
            write_reg(SIO_OUTPUT_XOR, GPIO17_MASK | GPIO21_MASK);
            let next_alarm = read_reg(TIMER_RAW_LOW).wrapping_add(BLINK_INTERVAL_US);
            write_reg(TIMER_ALARM0, next_alarm);
        }
    }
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
        write_reg(SIO_OUTPUT_SET, GPIO17_MASK);
        write_reg(SIO_OUTPUT_ENABLE_SET, GPIO17_MASK | GPIO21_MASK);

        write_reg(TIMER_INTERRUPT_STATUS, TIMER_ALARM0_IRQ_MASK);
        let first_alarm = read_reg(TIMER_RAW_LOW).wrapping_add(BLINK_INTERVAL_US);
        write_reg(TIMER_ALARM0, first_alarm);
        let timer_interrupts = read_reg(TIMER_INTERRUPT_ENABLE) | TIMER_ALARM0_IRQ_MASK;
        write_reg(TIMER_INTERRUPT_ENABLE, timer_interrupts);
        write_reg(NVIC_INTERRUPT_CLEAR_PENDING, NVIC_TIMER_IRQ_0_MASK);
        write_reg(NVIC_INTERRUPT_SET_ENABLE, NVIC_TIMER_IRQ_0_MASK);
    }

    loop {
        unsafe { core::arch::asm!("wfi", options(nomem, nostack)) };
    }
}