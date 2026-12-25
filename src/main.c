/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 */
#include <stdio.h>

#include "DSA/dsa_version.h"

int main() {
    printf("DSALIB! v %s\n", dsa_version_string());
    return dsa_version() == DSA_VERSION ? 0 : 1;
}
