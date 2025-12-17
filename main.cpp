#include <iostream>
#include <cmath>

// All OpenCL headers
#if defined(__APPLE__) || defined(MACOSX)
#include <OpenCL/opencl.h>
#else
#include <CL/opencl.h>
#endif
#include "clutils.h"
#include "utils.h"

void printUsage(){
  printf("PoC Usage\n");
  printf("\n");
  printf("poc.out -q [-p [int] -d [int]]\n");
  printf("\n");
  printf("filename     the filename that holds the matrix data\n");
  printf("\n");
  printf("-h           Display the help file\n");
  printf("-q           Quiet mode. Suppress all text output.\n");
  printf("\n");
  printf("-p [int]     Choose the platform (must choose both platform and device)\n");
  printf("-d [int]     Choose the device (must choose both platform and device)\n");
}

int parseCommandline(int argc, char *argv[], int *q, int *p, int *d) {
  int i;
  if (argc < 2)
    return 1; // error
  char flag;

  for (i = 1; i < argc; i++) {
    if (argv[i][0] == '-') { // flag
      flag = argv[i][1];
      switch (flag) {
      case 'h': // help
        return 1;
        break;
      case 'q': // quiet
        *q = 1;
        break;
      case 'p': // platform
        i++;
        *p = atoi(argv[i]);
        break;
      case 'd': // device
        i++;
        *d = atoi(argv[i]);
        break;
      }
    }
  }
  if ((*d >= 0 && *p < 0) ||
      (*p >= 0 &&
       *d < 0)) // both p and d must be specified if either are specified
    return 1;
  return 0;
}

int main(int argc, char *argv[]) {
  int platform = 0, device = 0, quiet = 0;

  // parse command line
  if (parseCommandline(argc, argv, &quiet, &platform, &device)) {
    printUsage();
    return 1;
  }

  auto context = cl_init_context(platform, device, quiet);

  // 1. set up kernel
  cl_kernel poc_kernel;
  cl_int status;
  cl_program cl_NN_program;
  cl_NN_program = cl_compileProgram((char *)"poc_kernel.cl", NULL);

  poc_kernel = clCreateKernel(cl_NN_program, "poc", &status);
  status =
      cl_errChk(status, (char *)"Error Creating Nearest Neighbor kernel", true);
  if (status)
    exit(1);
  // 2. set up memory on device and send ipts data to device
  // copy ipts(1,2) to device
  // also need to alloate memory for the distancePoints
  cl_mem out = cl_allocBuffer(sizeof(float));

  cl_int error = 0;

  cl_int argchk;
  argchk = clSetKernelArg(poc_kernel, 0, sizeof(cl_mem), (void *)&out);

  int fout=0;

  cl_command_queue command_queue = cl_getCommandQueue();
  cl_event writeEvent, kernelEvent, readEvent;
  error = clEnqueueWriteBuffer(command_queue, out,
                               1, // change to 0 for nonblocking write
                               0, // offset
                               sizeof(float), &fout, 0, NULL, &writeEvent);

  // 4. enqueue kernel
  size_t globalWorkSize[1];
  globalWorkSize[0] = 1;
  // printf("Global Work Size: %zu\n",globalWorkSize[0]);

  error = clEnqueueNDRangeKernel(command_queue, poc_kernel, 1, 0,
                                 globalWorkSize, NULL, 0, NULL, &kernelEvent);

  cl_errChk(error, "ERROR in Executing Kernel pop", true);

  // Read the result back to host
  error = clEnqueueReadBuffer(command_queue, out, CL_TRUE, 0, sizeof(float), &fout, 0, NULL, &readEvent);
  cl_errChk(error, "ERROR in Reading Buffer", true);

  std::cout << "out " << fout << std::endl;
  return 0;
}