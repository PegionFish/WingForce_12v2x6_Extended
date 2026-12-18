#pragma once

// Called periodically from the housekeeping task to complete deferred OTA
// self-verification (see ota_verify.cpp).
void ota_verify_tick();
