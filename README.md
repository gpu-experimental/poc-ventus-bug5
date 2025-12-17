
# Description

The vmv.x.s instruction hangs up the GPU core without reporting an invalid instruction error.
   
This may lead to DoS

Please see `poc_kernel.cl` for details.


# Requirement

ventus-env commit id: 7e9790708d58ebf697d74fa8dadbaafa1232ca1d

# Build

```bash
cd ventus-env/
source env.sh
cd poc
make
VENTUS_BACKEND=rtlsim  make run
```

The RTL simulation should enter a state where no register write-back events occur.

# Cross check

To further demonstrate that the above behavior is abnormal, we can examine the results from Spike (the golden reference model):

```bash
VENTUS_BACKEND=spike  make run
```

It would successfully print:
```
out 31
```