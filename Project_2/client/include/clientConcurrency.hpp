#pragma once

#include "ArgumentParser.hpp"
#include "logger.hpp"
#include "util.hpp"
#include "clientUtil.hpp"
#include "socketCommunicationHandler.hpp"

// Set the concurrency of the server
int setConcurrency(ArgumentParser* args);