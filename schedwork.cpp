#ifndef RECCHECK
#include <set>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
// add or remove necessary headers as you please

#endif

#include "schedwork.h"
// d = scheduled workers
// k = possible workers
// n = days
// m = maxshifts

using namespace std;

// a constant that can be used to indicate an INVALID 
// worker ID if that is useful to your implementation.
// Feel free to not use or delete.
static const Worker_T INVALID_ID = (unsigned int)-1;


// Add prototypes for any helper functions here
bool scheduleHelper(
  const AvailabilityMatrix& avail,
  const size_t dailyNeed,
  const size_t maxShifts,
  DailySchedule& sched,
  std::vector<size_t> used,
  size_t day,
  size_t slot
);


// Add your implementation of schedule() and other helper functions here

bool schedule(
    const AvailabilityMatrix& avail,
    const size_t dailyNeed,
    const size_t maxShifts,
    DailySchedule& sched
)
{
    if(avail.size() == 0U){
        return false;
    }
    sched.clear();
    // Add your code below
    size_t n = avail.size(); // n = days
    size_t k = avail[0].size(); // k = number of worker

    //check for possibility 
    if (dailyNeed > k){
      return false;
      // impossible to have more workers than existing workers
    }

    sched.resize(n); // n empty rows in schedule , one row = one day
    std::vector<size_t> used(k,0);// shifts used k initialized to 0

    return scheduleHelper(avail, dailyNeed, maxShifts,sched,used,0,0);
}

//helper function
bool scheduleHelper(
    const AvailabilityMatrix& avail,
    const size_t dailyNeed,
    const size_t maxShifts,
    DailySchedule& sched,
    std::vector<size_t> used,
    size_t day,
    size_t slot
)
{
    size_t n = avail.size(); // n = days
    size_t k = avail[0].size(); // k = number of worker
    //base case
    if(day == n){
      return true; // every day and all slots filled
    }

    //current day filled, move to next day
    if(slot == dailyNeed){
      return scheduleHelper(avail, dailyNeed,maxShifts, sched, used, day+1,0);
    }

    //asigning worker to a day and slot
    // w = worker
    for(size_t w = 0; w < k ; w++){
      // 3 checks for wokrer
      //check current day availability for that worker
      if(!avail[day][w]){
        continue;
      }

      //check worker shift count, cannot exceed max shift
      if((used[w]>=maxShifts) == true ){
        continue;
      }

      //check if already scheduled for the same day
      bool sameDay = false;
      for (size_t i=0; i<sched[day].size();i++){
        if(sched[day][i] == w){
          sameDay = true;
          break;
        }
      }
      if(sameDay == true){
        continue;
      }

      //try schedule the worker
      sched[day].push_back(w);
      used[w]++;

      //recursive call to fill next slot
      if(scheduleHelper(avail, dailyNeed,maxShifts, sched, used, day,slot+1) == true){
        return true;// found complete scheduled
      }

      //undo choice and try other worker
      sched[day].pop_back();
      used[w]--;

    }
    return false;//no worker fits, path fails, go back
}
