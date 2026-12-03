#include "Flight.h"
#include "Validation.h"

static const char* STATUS_NAMES[] = { "Scheduled", "Delayed", "Emergency", "Departed", "Landed", "Cancelled" };

bool isWaiting(Status s) {
    return s == SCHEDULED || s == DELAYED || s == EMERGENCY;
}

int calcScore(Status status, int delay) {
    switch (status) {
        case EMERGENCY: return 300 + delay;
        case DELAYED:   return 200 + delay;
        case SCHEDULED: return 100 + delay;
        default:        return 0;
    }
}

string statusToString(Status status) {
    return STATUS_NAMES[status];
}

bool parseStatus(const string& text, Status& out) {
    for (int i = 0; i <= CANCELLED; i++) {
        if (equalsIgnoreCase(text, STATUS_NAMES[i])) {
            out = (Status)i;
            return true;
        }
    }
    return false;
}
