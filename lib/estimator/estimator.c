/* SPDX-License-Identifier: MIT */
#include <rfc/estimator.h>

void rfc_estimator_init(struct rfc_estimator *est)
{
	*est = (struct rfc_estimator){0};
}
