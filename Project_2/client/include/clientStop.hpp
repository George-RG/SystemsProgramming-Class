#pragma once

#include "ArgumentParser.hpp"
#include "logger.hpp"
#include "util.hpp"
#include "clientUtil.hpp"
#include "socketCommunicationHandler.hpp"

// Try to remove the specified job from the server
int stopJob(ArgumentParser* args);