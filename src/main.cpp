#include <iostream>
#include <thread>
#include <vector>
#include <mutex>

std::vector<bool> seats(10, false);
std::mutex seatMutex;
std::mutex coutMutex;

void bookSeat(int customerId)
{
    int bookedSeat = -1;

    {
        std::lock_guard<std::mutex> lock(seatMutex);

        for (int i = 0; i < seats.size(); i++)
        {
            if (!seats[i])
            {
                seats[i] = true;
                bookedSeat = i;
                break;
            }
        }
    }

    {
        std::lock_guard<std::mutex> printLock(coutMutex);

        if (bookedSeat != -1)
        {
            std::cout << "Customer " << customerId
                      << " booked seat #" << bookedSeat << "\n";
        }
        else
        {
            std::cout << "Customer " << customerId
                      << " failed to book. No seats available.\n";
        }
    }
}

int main()
{
    std::vector<std::thread> customers;

    for (int i = 1; i <= 15; i++)
    {
        customers.emplace_back(bookSeat, i);
    }

    for (auto &t : customers)
    {
        t.join();
    }

    std::cout << "\nFinal Seat Status:\n";

    for (int i = 0; i < seats.size(); i++)
    {
        std::cout << "Seat " << i << ": "
                  << (seats[i] ? "Booked" : "Available") << "\n";
    }

    return 0;
}