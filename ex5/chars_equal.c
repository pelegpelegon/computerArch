/* 333135440 Peleg Sacher */
/*
    the output result is updated to the register storing it (usually rax because its the output of the function), therefore the constraint is "=r",
    in the input i am reading from the input registers that store a and b therefore the constraints "r",
    and in clobber list, theres only "%al" because thats the only register (other then input and output) i used
*/

int chars_equal(int a, int b) {
    int result;
    asm ("cmpl %[a], %[b]           # compares a and b\n\t"
         "setz %%al                 # saves the zero flag in %al\n\t"
         "movzbl %%al, %[result]    # zero extend the result to the result variable"
        : [result] "=r" (result)    /* output */
        : [a] "r" (a), [b] "r" (b)  /* intput */
        : "%al"                     /* overwrites */
    );

    return result;
}

