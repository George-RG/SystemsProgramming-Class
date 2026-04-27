#pragma once

#include "ArgumentParser.hpp"
#include "logger.hpp"
#include "util.hpp"
#include "clientUtil.hpp"
#include "socketCommunicationHandler.hpp"

// Send a job to be executed by the server
int issueJob(ArgumentParser* args);
