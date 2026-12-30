/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 */
#include <stdio.h>

#include "DSA/dsa_version.h"
#include "DEMO/demo_array.h"
#include "DEMO/demo_dynamic_array.h"
#include "DEMO/demo_ring.h"

int main() {
    printf("DSALIB! v %s\n", dsa_version_string());
    demo_array();
    demo_dynamic_array();
    demo_ring();
    return dsa_version() == DSA_VERSION ? 0 : 1;
}
