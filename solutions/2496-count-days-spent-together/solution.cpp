class Solution {
private:
    int toDayOfYear(const string& date) {
        static const int prefixDays[12] = {
            0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334
        };
        int month = stoi(date.substr(0, 2));
        int day = stoi(date.substr(3, 2));
        return prefixDays[month - 1] + day;
    }

public:
    int countDaysTogether(string arriveAlice, string leaveAlice, string arriveBob, string leaveBob) {
        int startAlice = toDayOfYear(arriveAlice);
        int endAlice = toDayOfYear(leaveAlice);
        int startBob = toDayOfYear(arriveBob);
        int endBob = toDayOfYear(leaveBob);

        int overlapStart = max(startAlice, startBob);
        int overlapEnd = min(endAlice, endBob);

        return max(0, overlapEnd - overlapStart + 1);
    }
};
