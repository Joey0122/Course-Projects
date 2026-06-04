#include <iostream>
#include <string>
#include "dlist.h"

using std::cin;
using std::cout;
using std::string;

namespace {
struct Call {
    int timestamp{0};
    string name;
    string status;
    int duration{0};
};

struct CallQueues {
    Dlist<Call> platinum;
    Dlist<Call> gold;
    Dlist<Call> silver;
    Dlist<Call> regular;
};

void enqueue_calls(int current_tick, Dlist<Call>& incoming, CallQueues& queues) {
    while (!incoming.isEmpty()) {
        Call * const incoming_call = incoming.removeFront();
        if (incoming_call->timestamp == current_tick) {
            cout << "Call from " << incoming_call->name << " a " << incoming_call->status << " member\n";
            if (incoming_call->status == "platinum") {
                queues.platinum.insertBack(incoming_call);
            } else if (incoming_call->status == "gold") {
                queues.gold.insertBack(incoming_call);
            } else if (incoming_call->status == "silver") {
                queues.silver.insertBack(incoming_call);
            } else {
                queues.regular.insertBack(incoming_call);
            }
        } else {
            incoming.insertFront(incoming_call);
            break;
        }
    }
}

Call* fetch_next_call(CallQueues& queues) {
    if (!queues.platinum.isEmpty()) {
        return queues.platinum.removeFront();
    }
    if (!queues.gold.isEmpty()) {
        return queues.gold.removeFront();
    }
    if (!queues.silver.isEmpty()) {
        return queues.silver.removeFront();
    }
    if (!queues.regular.isEmpty()) {
        return queues.regular.removeFront();
    }
    return nullptr;
}
}  // namespace

int main() {
    try {
        int num_events = 0;
        if (!(cin >> num_events)) {
            return 0;
        }

        Dlist<Call> incoming;
        for (int i = 0; i < num_events; ++i) {
            Call * const new_call = new Call;
            if (!(cin >> new_call->timestamp >> new_call->name >> new_call->status >> new_call->duration)) {
            delete new_call;
            break;
        }
        incoming.insertBack(new_call);
        }

        CallQueues queues;
        int current_tick = 0;
        int busy_until = 0;

        while (!incoming.isEmpty() || !queues.platinum.isEmpty() || !queues.gold.isEmpty() ||
               !queues.silver.isEmpty() || !queues.regular.isEmpty() || busy_until > current_tick) {
            cout << "Starting tick #" << current_tick << "\n";

            enqueue_calls(current_tick, incoming, queues);

            if (busy_until <= current_tick) {
                const Call * const call_to_answer = fetch_next_call(queues);

                if (call_to_answer != nullptr) {
                    cout << "Answering call from " << call_to_answer->name << "\n";
                    busy_until = current_tick + call_to_answer->duration;
                    delete call_to_answer;
                }
            }

            current_tick++;
        }

        cout << "Starting tick #" << current_tick << "\n";
    } catch (...) {
        return 1;
    }

    return 0;
}
