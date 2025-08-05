#include "monitoring.h"

#include <iostream>

using namespace std;

int main(){
	monitoring::Monitoring m;
        m.start();
	
    int sum = 0;
    for (int i = 0; i < 1000; ++i) {
        sum += i;
    }

    m.stop();

    std::cout << "Result: " << sum << "\n";
    m.printReport();

    if (m.meetsConstraints(1000, 64)) {
        std::cout << "✅ Constraints met: <= 1ms and <= 64KB\n";
    } else {
        std::cout << "❌ Constraints NOT met\n";
    }
	return 0;
}
