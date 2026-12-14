use core::ptr::{addr_of, addr_of_mut};

type Handler = extern "C" fn();

const fn peripheral_interrupt_handlers() -> [Option<Handler>; 32] {
    let mut handlers = [Some(default_handler as Handler); 32];
    handlers[0] = Some(crate::timer_irq_0_handler);
    handlers
}

unsafe extern "C" {
    static _estack: u32;
    static _sidata: u32;
    static mut _sdata: u32;
    static mut _edata: u32;
    static mut _sbss: u32;
    static mut _ebss: u32;
}

#[repr(C)]
struct VectorTable {
    initial_stack_pointer: *const u32, // Vector 0
    reset_handler: Handler,            // Vector 1
    nmi: Handler,                      // Vector 2
    hard_fault: Handler,               // Vector 3
    reserved_4_to_10: [usize; 7],      // Vectors 4-10
    svcall: Handler,                   // Vector 11
    reserved_12_to_13: [usize; 2],     // Vectors 12-13
    pendsv: Handler,                   // Vector 14
    systick: Handler,                  // Vector 15
    peripheral_interrupts: [Option<Handler>; 32], // Vectors 16-47
}

// The immutable table is read by the CPU and contains linker-provided addresses.
unsafe impl Sync for VectorTable {}

#[used]
#[no_mangle]
#[link_section = ".vector_table"]
static RUST_VECTOR_TABLE: VectorTable = VectorTable {
    initial_stack_pointer: addr_of!(_estack),
    reset_handler: reset_handler,
    nmi: default_handler,
    hard_fault: default_handler,
    reserved_4_to_10: [0; 7],
    svcall: default_handler,
    reserved_12_to_13: [0; 2],
    pendsv: default_handler,
    systick: default_handler,
    peripheral_interrupts: peripheral_interrupt_handlers(),
};

extern "C" fn reset_handler() {
    unsafe {
        let mut source = addr_of!(_sidata);
        let mut destination = addr_of_mut!(_sdata);
        let data_end = addr_of_mut!(_edata) as usize;

        while (destination as usize) < data_end {
            destination.write(source.read());
            source = source.add(1);
            destination = destination.add(1);
        }

        let mut bss = addr_of_mut!(_sbss);
        let bss_end = addr_of_mut!(_ebss) as usize;
        while (bss as usize) < bss_end {
            bss.write(0);
            bss = bss.add(1);
        }
    }

    crate::main()
}

extern "C" fn default_handler() {
    loop {}
}
