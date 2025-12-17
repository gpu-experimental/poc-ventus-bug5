//#pragma OPENCL EXTENSION cl_khr_byte_addressable_store : enable
__kernel void poc(__global int *out) {
    int c;
	__asm volatile(
       "vid.v v1 \n"
       ".insn r 0x57, 2, 0x21, %0, x0, v1" // vmv.x.s
               : "=r"(c) 
               );
    *(__global int*)out = c;
}