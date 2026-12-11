#include "storage/CsvStorage.h"
#include "controllers/ParkingController.h"
#include "views/WebPortalView.h"

int main() {
    CsvStorage storage("scpms_");
    SimplePaymentGateway gateway;

    ParkingController controller(&storage, &gateway);
    WebPortalView view(controller);

    view.run();
    return 0;
}
