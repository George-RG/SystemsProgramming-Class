#pragma once

#include "ArgumentParser.hpp"
#include "logger.hpp"
#include "util.hpp"
#include "clientUtil.hpp"
#include "socketCommunicationHandler.hpp"

// Request all the pending jobs from the server
int pollJobs(ArgumentParser* args);