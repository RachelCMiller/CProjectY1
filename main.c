#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

//CONSTANTS

//file constants
#define SALES_FILE "carSales.csv"
#define CAR_STOCK_FILE "carStock.csv"
#define FILE_OPENED 0
#define FILE_CLOSED 1
#define FILE_ERROR 2

//boolean constants
#define TRUE 1
#define FALSE 0
#define YES 1
#define NO 0

//string length constants
#define MAX_STRING_LENGTH 201
#define SHORT_STRING_LENGTH 20
//to concat car manu and model (-1 for only one null)
#define CONCAT_SHORT_STRING_LENGTH (2 * SHORT_STRING_LENGTH - 1)

//discount related constants
#define NO_DISCOUNT 0
#define IS_DISCOUNT 1
#define JOB_DISCOUNT 2
#define AGE_DISCOUNT 3
#define JOB_DISCOUNT_PERCENT 0.1f
#define AGE_DISCOUNT_PERCENT 0.05f
#define IS_VALID_JOB 'y'
#define IS_NOT_VALID_JOB 'n'
#define AGE_DISCOUNT_MIN 18
#define AGE_DISCOUNT_MAX 25

//optional extra costs (percents of car price)
#define WARRANTY_COST 0.07f
#define TINT_COST 0.005f

//menu option constants
#define MENU_OPTION_BUY 1
#define MENU_OPTION_ADD_REVIEW 2
#define MENU_OPTION_VIEW_STOCK 3
#define MENU_OPTION_VIEW_MANU_SALES 4
#define MENU_OPTION_VIEW_CUS_SALES 5
#define MENU_OPTION_VIEW_CUS_REVIEWS 6
#define MENU_OPTION_EXIT 0
#define MENU_OPTION_RETURN_MENU 99
//way to abandon the sale return to the main menu
#define NO_MODEL_WANTED -1
//way to change the model being purchased
#define DIFFERENT_MODEL_WANTED -2
#define DIFFERENT_COLOUR_WANTED -3

//other constants
#define MAX_SALES 1680 //30 of each colour of each model is 1680 cars to start with and therefore max sales
#define EFFECTIVELY_ZERO 0.0001f

//STRUCTS AND THEIR ENUMS

typedef enum {I7, SPRING, IONIQ_5_N, NIRO_EV, FOUR, SCENIC_E_TECH, FRONTERA, VID7, MAX_CARS} CAR_MODEL; //ID7 wasn't working properly so called VID7, 4 needs to be written as FOUR
typedef enum {GREY, BLACK, WHITE, BLUE, RED, SILVER, GREEN, MAX_COLOURS} CAR_COLOURS;

typedef struct carInfoStruct {
    char model[SHORT_STRING_LENGTH];
    char manufacturer[SHORT_STRING_LENGTH];
    float price;
    float battery;
    short modelID;
    unsigned short manufactureYear;
    unsigned short range;
} carInfoStruct;

typedef struct carStockStruct {
    float manuModelRevenue;
    short modelID;
    unsigned short level[MAX_COLOURS];
    unsigned short numberSold[MAX_COLOURS];
} carStockStruct;

typedef struct saleStruct {
    char feedback[MAX_STRING_LENGTH];
    char customerName[MAX_STRING_LENGTH];
    char date[80];
    float carPrice;
    float discountPercent;
    float discountWorth;
    float extendedWarranty;
    float carTint;
    short anyDiscount;
    short carColour;
    short rating;
    short saleID;
    short modelID;
    short customerAge;
    short carsBought;
} saleStruct;

//FUNCTION DECLARATIONS

//FILE FUNCTIONS
static void readDataFromSalesFile(saleStruct *sale, short *saleNumber);

static void fillCarStockStruct(carStockStruct *carStock);

static void readDataFromCarStockFile(carStockStruct *carStock);

static void saveDataToSalesFile(const saleStruct *sale, const short saleNumber);

static void saveDataToCarStockFile(const carStockStruct *carStock);

//GETTING USER INPUT AND BASIC VALIDATION
static int getUserYesOrNo(char *prompt);

static int validateInt(void);

static short menu_orderPreference(const short orderLimit);

static void trimText(char *string);

static void removeComma(char *string);

static const char *validateString(char *prompt);

static const char *getCustomerText(char *prompt, char *textWanted);

//PRINT FORMATTING
static void printTableBorders(const short width);

static const char *concatCarName(const char *manu, const char *model);

static const char *shortenCustomerName(const char *name);

static char *menu_categoriseCarColour(const short carColour);

static const char *printStarRating(const short saleRating);

static char *printValueOrNA(const float value);

//PRINTING COLOUR LEVELS
typedef void (*whatPrintingColoursFor)(const carInfoStruct *carInfo, const carStockStruct *carStock);

static void menu_printColourStock(const carInfoStruct *carInfo, const carStockStruct *carStock, const whatPrintingColoursFor fn);

//QSORT COMPARATIVE FUNCTIONS
static int compareByCarInfoManuYearDesc(const void *a, const void *b);

static int compareByCarInfoManuYearAsc(const void *a, const void *b);

static int compareByCarInfoBatteryDesc(const void *a, const void *b);

static int compareByCarInfoBatteryAsc(const void *a, const void *b);

static int compareByCarInfoRangeDesc(const void *a, const void *b);

static int compareByCarInfoRangeAsc(const void *a, const void *b);

static int compareByCarInfoPriceDesc(const void *a, const void *b);

static int compareByCarInfoPriceAsc(const void *a, const void *b);

static int compareByCarStockLevelDesc(const void *a, const void *b);

static int compareByCarStockLevelAsc(const void *a, const void *b);

static int compareByCarInfoModelAsc(const void *a, const void *b);

static int compareByCarStockManuSalesTotalDesc(const void *a, const void *b);

static int compareByCarStockManuSalesTotalAsc(const void *a, const void *b);

static int compareByCarStockManuSalesUnitDesc(const void *a, const void *b);

static int compareByCarStockManuSalesUnitAsc(const void *a, const void *b);

static int compareByCarStockModelAsc(const void *a, const void *b);

static int compareBySalesSaleIDAsc(const void *a, const void *b);

static int compareBySalesSaleIDDesc(const void *a, const void *b);

static int compareBySalesCustomerNameAsc(const void *a, const void *b);

static int compareBySalesCustomerNameDesc(const void *a, const void *b);

static int compareBySaleCarBoughtAsc(const void *a, const void *b);

static int compareBySaleCarBoughtDesc(const void *a, const void *b);

static int compareBySalesSaleAmountAsc(const void *a, const void *b);

static int compareBySalesSaleAmountDesc(const void *a, const void *b);

static int compareBySalesDiscountGivenAsc(const void *a, const void *b);

static int compareBySalesDiscountGivenDesc(const void *a, const void *b);

static int compareBySalesExtendedWarrantyValueAsc(const void *a, const void *b);

static int compareBySalesExtendedWarrantyValueDesc(const void *a, const void *b);

static int compareBySalesTintedWindowValueAsc(const void *a, const void *b);

static int compareBySalesTintedWindowValueDesc(const void *a, const void *b);

typedef int (*sortCompareFunction)(const void *a, const void *b);

static void orderByCarInfo(carInfoStruct *carInfo, const sortCompareFunction fn);

static void orderByCarStock(carStockStruct *carStock, const sortCompareFunction fn);

static void orderBySale(saleStruct *sale, const sortCompareFunction fn, const short saleNumber);

//UPDATE TOTALS
static float saleTotal(const float *basicPrice, const float *warranty, const float *tint);

static unsigned short getTotalStockLeft(const carStockStruct *carStock);

static unsigned short getTotalStockSold(const carStockStruct *carStock);

static float getTotalCarRevenue(const carStockStruct *carStock);

static int getDiscountsGiven(const saleStruct *sale, const short saleNumber);

static float getTotalDiscountValue(const saleStruct *sale, const short saleNumber);

static unsigned short totalModelLevel(const carStockStruct* cS);

static unsigned short totalModelSold(const carStockStruct* cS);

static int warrantiesSold(const saleStruct *sale, const short saleNumber);

static float warrantiesValueSold(const saleStruct *sale, const short saleNumber);

static int tintsSold(const saleStruct *sale, const short saleNumber);

static float tintValueSold(const saleStruct *sale, const short saleNumber);

//MAIN MENU
static void menu_printOptions();

static char menu_options(void);

static void pauseProgram(const char userMenuChoice);

//BUY
static int menu_buy_totalCarStock(const unsigned short available, short *userMenuChoice);

static int menu_buy_maxSalesReached(const short saleNumber, short *userMenuChoice);

static short customerAge(void);

static void menu_buy_currentStock(const carInfoStruct *carInfo, const carStockStruct *carStock);

static int menu_buy_selectCarToPurchase(const carInfoStruct *carInfo, const carStockStruct *carStock);

static int menu_buy_chooseColour(const carStockStruct *cS);

static int menu_buy_whereNext(const short optionLimit);

static int menu_buy_handleNotWantingToBuy();

static int menu_buy_handleNotEnoughCars(const short numberBoughtPlaceholder, const unsigned short stockLevel);

static int menu_buy_handleWantingMoreThan5();

static short menu_buy_numberCarsWanted(const short numberOfColourWanted);

static void menu_buy_updateSaleStructPostSale(saleStruct *s, const short saleNumber, const short numberBoughtPlaceholder, const short colourWanted, const float price, const short modelWanted);

static void menu_buy_recordPurchaseDate(char *date);

static void menu_buy_decideIfDiscount(unsigned short *giveDiscount, float *discountWorth, float *saleCarPrice, const short customerAge);

static void menu_buy_switchPrintDiscountInfo(const unsigned short giveDiscount, saleStruct *s);

static void menu_buy_printDiscountInfo(const float discountPercent, const char *discountType, saleStruct *s);

static void menu_buy_extendedWarranty(const char *manufacturer, const char *model, const float price, float *warranty, const short carsBought);

static void menu_buy_tintWindows(const char *manufacturer, const char *model, const float price, float *tint, const short carsBought);

static int menu_buy_getCustomerRating(void);

static void menu_buy_customerLeaveReview(short *rating, char *feedback);

static void menu_buy_updateStockPostSale(const short stockBought, const float saleCarPrice, unsigned short *stockLevel, unsigned short *stockSold, float *manufacturerRevenue);

static void menu_buy_printSaleSummary(const unsigned short stockLevel, const char *manufacturer, const char *model, const saleStruct *s);

static int menu_buy_askCarsWantedThenBuy(carStockStruct *cS, saleStruct *s, const carInfoStruct *cI, const short saleNumber, const short modelWanted);

static int menu_buy_chooseModel(carStockStruct *carStock, const carInfoStruct *carInfo, saleStruct *s, const short saleNumber);

static int menu_buyCar(carStockStruct *carStock, const carInfoStruct *carInfo, saleStruct *s, const short saleNumber, short *userMenuChoice);

//LEAVE REVIEW
static void menu_review_leaveLater(saleStruct *sale, const short saleNumber);

//VIEW STOCK
static void menu_stock_printStockViewOptions();

static void menu_stock_printTitleAndHeader();

static void menu_stock_printByCarInfo(const carInfoStruct *carInfo, const carStockStruct *carStock);

static void menu_stock_printColourOptionsStockByCarInfo(const carInfoStruct *carInfo, const carStockStruct *carStock);

static void menu_stock_printByCarStock(const carInfoStruct *carInfo, const carStockStruct *carStock);

static void menu_stock_printColourOptionsStockByCarStock(const carInfoStruct *carInfo, const carStockStruct *carStock);

static void menu_stock_viewStock(carStockStruct *carStock, carInfoStruct *carInfo);

//MANUFACTURER SALES
static void menu_manu_choosePrintOrder();

static void menu_manu_printByCarStock(const carStockStruct *carStock, const carInfoStruct *carInfo);

static void menu_manu_printColourOptions(const carInfoStruct *carInfo, const carStockStruct *carStock);

static void menu_manu_viewManuSales(const carInfoStruct *carInfo, carStockStruct *carStock);

//CUSTOMER SALES
static void menu_customer_printOrderingOptions();

static void menu_customer_printIndividual(const saleStruct *sale, const carInfoStruct *carInfo, const short saleNumber);

static void menu_customer_printTotals(const short saleNumber, const saleStruct *sale, const carStockStruct *carStock);

static void menu_customer_viewCustomerSales(const short saleNumber, const carInfoStruct *carInfo, saleStruct *sale, const carStockStruct *carStock);

//VIEW REVIEWS HERE
static void menu_reviews_print(const short saleNumber, const carInfoStruct *carInfo, const carStockStruct *carStock, const saleStruct *sale);

static void menu_reviews_viewReviews(const short saleNumber, const carInfoStruct *carInfo, const carStockStruct *carStock, const saleStruct *sale);

//EXIT
static void menu_exit(const saleStruct *sale, const short saleNumber, const carStockStruct *carStock, short *userMenuChoice);

//MAIN HERE

int main(void) {
    //clion debugger not working without the below
    setbuf(stdout, 0);

    carInfoStruct carInfo[MAX_CARS] = {
        {"i7", "BMW", 101765, 105.7, I7, 2022, 387},
        {"Spring", "Darcia", 14995, 26.8, SPRING, 2021, 140},
        {"Ioniq 5 N", "Hyundai", 65000, 84, IONIQ_5_N,  2023, 278},
        {"Niro EV", "Kia", 13000, 39, NIRO_EV, 2022, 283},
        {"4", "Polestar", 59900, 100, FOUR, 2024, 385},
        {"Scenic E-Tech", "Renault", 37495, 60, SCENIC_E_TECH, 2024, 379},
        {"Frontera", "Vauxhall", 23495, 44, FRONTERA, 2024, 248},
        {"ID.7", "Volkswagen", 50550, 77, VID7, 2023, 436}};
    carStockStruct carStock[MAX_CARS];
    saleStruct sale[MAX_SALES];

    //main variables
    short saleNumber = 0;
    short userMenuChoice;

    readDataFromSalesFile(sale, &saleNumber);
    readDataFromCarStockFile(carStock);

    do {
        userMenuChoice = menu_options();
        switch (userMenuChoice) {
            case MENU_OPTION_BUY:
                if (menu_buyCar(carStock, carInfo, &sale[saleNumber], saleNumber, &userMenuChoice) == 1) {
                    saleNumber++;
                }
                break;
            case MENU_OPTION_ADD_REVIEW:
                menu_review_leaveLater(sale, saleNumber);
                break;
            case MENU_OPTION_VIEW_STOCK:
                menu_stock_viewStock(carStock, carInfo);
                break;
            case MENU_OPTION_VIEW_MANU_SALES:
                menu_manu_viewManuSales(carInfo, carStock);
                break;
            case MENU_OPTION_VIEW_CUS_SALES:
                menu_customer_viewCustomerSales(saleNumber, carInfo, sale, carStock);
                break;
            case MENU_OPTION_VIEW_CUS_REVIEWS:
                menu_reviews_viewReviews(saleNumber, carInfo, carStock, sale);
                break;
            case MENU_OPTION_EXIT:
                menu_exit(sale, saleNumber, carStock, &userMenuChoice);
                break;
            default:
                printf("How did you get here? The menu options should all be accounted for and a different option shouldn't be allowed to be chosen.\n");
        }
        pauseProgram(userMenuChoice);
    } while (userMenuChoice != MENU_OPTION_EXIT);

    printf("\nThank you! Come again!");
    return 0;
}

//FUNCTION DEFINITIONS

//FILE FUNCTIONS HERE
//fill sale struct with data from sales file
static void readDataFromSalesFile(saleStruct *sale, short *saleNumber) {
    FILE *file = fopen(SALES_FILE, "r");
    if (file == NULL) {
        return;
    }
    char buffer[MAX_STRING_LENGTH];
    //gets rid of descriptive one line header (feedback, customerName etc.) from CSV file as it's not part of the data
    fgets(buffer, sizeof(buffer), file);
    saleStruct *s = sale;
    while(1) {
        //if there isn't any data on the line stop reading
        const char *str = fgets(buffer, sizeof buffer, file);
        if (str == NULL) {
            break;
        }
        const int scanResult = sscanf(buffer, "%201[^,],%201[^,],%80[^,],%f,%f,%f,%f,%f,%hd,%hd,%hd,%hd,%hd,%hd,%hd",
            s->feedback, s->customerName, s->date, &s->carPrice, &s->discountPercent, &s->discountWorth, &s->extendedWarranty,
            &s->carTint, &s->anyDiscount, &s->carColour, &s->rating, &s->saleID, &s->modelID, &s->customerAge, &s->carsBought);
        trimText(buffer);
        if (scanResult == EOF) {
            break;
        }
        //if less than 15 bits of data were read, overwrite that line on the next loop
        if (scanResult < 15) {
            continue;
        }
        trimText(s->feedback);
        s++;
    }
    //set saleNumber as number of sales read (number of times s was incremented)
    *saleNumber = s - sale;
    fclose(file);
}

//if no/empty carStock, fill with these values
static void fillCarStockStruct(carStockStruct *carStock) {
    for (carStockStruct *cS = carStock; cS < carStock + MAX_CARS; cS++) {
        cS->manuModelRevenue = 0;
        for (int i = 0; i < MAX_COLOURS; i++) {
            cS->level[i] = 30;
            cS->numberSold[i] = 0;
        }
        //cS - carStock evaluates to index reached in the for loop
        cS->modelID = cS - carStock;
    }
}

//fill carStock struct with data from car stock file
static void readDataFromCarStockFile(carStockStruct *carStock) {
    FILE *file = fopen(CAR_STOCK_FILE, "r");
    if (file == NULL) {
        fillCarStockStruct(carStock);
        return;
    }
    char buffer[MAX_STRING_LENGTH];
    //gets rid of descriptive one line header (manuModelRevenue, modelID etc.) from CSV file as it's not part of the data
    fgets(buffer, sizeof(buffer), file);
    carStockStruct *cS = carStock;
    while(1) {
        //if there isn't any data on the line stop reading
        const char *str = fgets(buffer, sizeof(buffer), file);
        if (str == NULL) {
            break;
        }
        //if adding additional colours they need adding to this part
        const int scanResult = sscanf(buffer, "%f,%hd,%hu,%hu,%hu,%hu,%hu,%hu,%hu,%hu,%hu,%hu,%hu,%hu,%hu,%hu", &cS->manuModelRevenue, &cS->modelID,
            &cS->level[GREY], &cS->level[BLACK], &cS->level[WHITE], &cS->level[BLUE], &cS->level[RED], &cS->level[SILVER], &cS->level[GREEN],
            &cS->numberSold[GREY], &cS->numberSold[BLACK], &cS->numberSold[WHITE], &cS->numberSold[BLUE], &cS->numberSold[RED], &cS->numberSold[SILVER], &cS->numberSold[GREEN]);
        if (scanResult == EOF) {
            break;
        }
        //if less than 16 bits of data were read, overwrite that line on the next loop
        if (scanResult < 16) {
            continue;
        }
        cS++;
    }
    fclose(file);
}

//save data from sale struct to sale file
static void saveDataToSalesFile(const saleStruct *sale, const short saleNumber) {
    FILE *file = fopen(SALES_FILE, "w");
    if (file == NULL) {
        return;
    }
    fprintf(file, "Feedback,CustomerName,Date,CarPrice,DiscountPercent,DiscountWorth,ExtendedWarranty,CarTint,AnyDiscount,Colour,Rating,SaleID,ModelID,CustomerAge,CarsBought\n");
    for (const saleStruct *s = sale; s < sale + saleNumber; s++) {
        fprintf(file, "%s,%s,%s,%.2f,%.2f,%.0f,%.2f,%.2f,%hd,%hd,%hd,%hd,%hd,%hd,%hd\n",
            s->feedback, s->customerName, s->date, s->carPrice, s->discountPercent, s->discountWorth, s->extendedWarranty,
            s->carTint, s->anyDiscount, s->carColour, s->rating, s->saleID, s->modelID, s->customerAge, s->carsBought);
    }
    fclose(file);
}

//save data from car stock struct to car stock file
static void saveDataToCarStockFile(const carStockStruct *carStock) {
    FILE *file = fopen(CAR_STOCK_FILE, "w");
    if (file == NULL) {
        return;
    }
    //if adding additional colours they need adding to this part
    fprintf(file, "ManuModelRevenue,ModelID,LevelGREY,LevelBLACK,LevelWHITE,LevelBLUE,LevelRED,LevelSILVER,LevelGREEN,NumberSoldGREY,NumberSoldBLACK,NumberSoldWHITE,NumberSoldBLUE,NumberSoldRED,NumberSoldSILVER,NumberSoldGREEN\n");
    for (const carStockStruct *cS = carStock; cS < carStock + MAX_CARS; cS++) {
        fprintf(file, "%.2f,%hd,%hu,%hu,%hu,%hu,%hu,%hu,%hu,%hu,%hu,%hu,%hu,%hu,%hu,%hu\n", cS->manuModelRevenue, cS->modelID,
            cS->level[GREY], cS->level[BLACK], cS->level[WHITE], cS->level[BLUE], cS->level[RED], cS->level[SILVER], cS->level[GREEN],
            cS->numberSold[GREY], cS->numberSold[BLACK], cS->numberSold[WHITE], cS->numberSold[BLUE], cS->numberSold[RED], cS->numberSold[SILVER], cS->numberSold[GREEN]);
    }
    fclose(file);
}

//GETTING USER INPUT AND BASIC VALIDATION HERE
//function for yes(1)/no(0) input and ask again if invalid input
static int getUserYesOrNo(char *prompt) {
    do {
        printf("%s", prompt);
        const char userRetry = fgetc(stdin);
        //while the user doesn't hit enter
        while (getchar() != '\n') {}
        if (tolower(userRetry) == 'y') {
            return 1;
        } else if (tolower(userRetry) == 'n') {
            return 0;
        } else {
            printf("Please only type 'y' or 'n'. Don't include the single quotes.\n");
        }
        // while 0/1 (y/n) not been returned
    } while (1);
}

//validate that the user number isn't a float/has chars attached, is negative
static int validateInt(void) {
    do {
        char placeholderString[MAX_STRING_LENGTH];
        printf("\nEnter whole number: ");
        char *ptr;
        if (fgets(placeholderString, sizeof(placeholderString), stdin) == NULL) {
            printf("Unexpected error, please try again.\n");
            continue;
        }
        //if the user hasn't just typed a number then space/enter, complain to them about it
        const int placeholderInt = strtoul(placeholderString, &ptr, 10);
        if ((*ptr != '\0') && (!isspace(*ptr))) {
            printf("\nPlease only enter positive whole numbers, not numbers with decimal points, letters or words.");
            continue;
        }
        return placeholderInt;
    } while (1);
}

//check user is entering a valid orderPreference number for ordering tables
static short menu_orderPreference(const short orderLimit) {
    do {
        const int orderPreference = validateInt();
        if (orderPreference < 0 || orderPreference > orderLimit) {
            printf("Please enter a number between 0 (for no preference) and %d.\n", orderLimit);
        } else {
            return orderPreference;
        }
    } while (1);
}

//(mainly to) avoid feedback being read in from file and given \n at the start
static void trimText(char *string) {
    while (isspace(string[0]) != 0) {
        memmove(string, string+1, strlen(string));
    }
    while (isspace(string[strlen(string) - 1]) != 0) {
        string[strlen(string) - 1] = '\0';
    }
}

//commas in csv file will cause problems so replace commas in user text input with spaces
static void removeComma(char *string) {
    for (size_t i = 0; i < strlen(string); i++) {
        if (string[i] == ',') {
            string[i] = ' ';
        }
    }
}

//validate that the user string: isn't blank, isn't too long (and show what they entered will be limited to), then trim to remove any \n
static const char *validateString(char *prompt) {
    static char placeholderString[MAX_STRING_LENGTH];
    do {
        printf("\n%s ", prompt);
        fgets(placeholderString, sizeof(placeholderString), stdin);
        if (*placeholderString == '\n') {
            printf("Please enter some text, this can't be left blank");
            continue;
        }
        if (!strchr(placeholderString, '\n')) {
            printf("\nPlease keep text to under 200 characters. Previous response limited to:\n");
            fflush(stdin);
            puts(placeholderString);
        } else {
            trimText(placeholderString);
            return placeholderString;
        }
    } while (1);
}

//get customer text (e.g. name/feedback) and show what will be stored to confirm they are happy with the text
static const char *getCustomerText(char *prompt, char *textWanted) {
    static char placeholderText[MAX_STRING_LENGTH];
    do {
        strncpy(placeholderText, validateString(prompt), MAX_STRING_LENGTH);
        trimText(placeholderText);
        removeComma(placeholderText);
        printf("Are you happy with \"%s\" as your %s? ", placeholderText, textWanted);
        if (getUserYesOrNo("'y' or 'n':") == YES) {
            return placeholderText;
        }
    } while (1);
}

//PRINT FORMATTING
//print lots of stars to create table border - does a line of specified length so will be called 3 times for whole table
static void printTableBorders(const short width) {
    for (int i = 0; i < width; i++) {
        putchar('*');
    }
    printf("\n");
}

//combine car manufacturer and model for some table printing
static const char *concatCarName(const char *manu, const char *model) {
    static char carName[CONCAT_SHORT_STRING_LENGTH];
    strcpy(carName, manu);
    strcat(carName, " ");
    strcat(carName, model);
    return carName;
}

//limit the customer name to the length available to be printed in the table (15 characters).
//If the name is longer than this, place "..." at the end
static const char *shortenCustomerName(const char *name) {
    if (strlen(name) < 16) {
        return name;
    }
    static char shortName[16] = "...............";
    for (int i = 0; i < 12; i++) {
        shortName[i] = name[i];
    }
    return shortName;
}

//translate the car colour number to the colour name when printing details
static char *menu_categoriseCarColour(const short carColour) {
    //if adding additional colours they need adding to this part
    char *lookUpTable[MAX_COLOURS] = {"Grey", "Black", "White", "Blue", "Red", "Silver", "Green"};
    return lookUpTable[carColour];
}

//printing rating with stars rather than numbers
static const char *printStarRating(const short saleRating) {
    switch (saleRating) {
        case 0:
            return ".....";
        case 1:
            return "*....";
        case 2:
            return "**...";
        case 3:
            return "***..";
        case 4:
            return "****.";
        case 5:
            return "*****";
        default:
            return "No rating given";
    }
}

//if the value of a discount/optional extra is (effectively) zero, print n/a instead of £0.00, otherwise print the value
static char *printValueOrNA(const float value) {
    static char bufferValue[SHORT_STRING_LENGTH];
    if (value < EFFECTIVELY_ZERO) {
        sprintf(bufferValue, "n/a");
    } else {
        sprintf(bufferValue, "\x9C%.2f", value);
    }
    return bufferValue;
}

//PRINTING COLOUR LEVELS HERE (stock/manu sales)
//separate function for printing a table of all the stock colours underneath the main stock/manu sales info (120 character line limit means it can't be displayed in one table as easily
//potential future improvement would be to alter that limit instead of 2 tables
static void menu_printColourStock(const carInfoStruct *carInfo, const carStockStruct *carStock, const whatPrintingColoursFor fn) {
    printf("Colour Options\n");
    //if adding additional colours they need adding to this part, and printTableBorder widths need changing
    printTableBorders(88);
    printf("* Car%18c | %-6s | %-6s | %-6s | %-6s | %-6s | %-6s | %-6s *\n", ' ',
        menu_categoriseCarColour(GREY), menu_categoriseCarColour(BLACK), menu_categoriseCarColour(WHITE), menu_categoriseCarColour(BLUE), menu_categoriseCarColour(RED), menu_categoriseCarColour(SILVER), menu_categoriseCarColour(GREEN));
    printTableBorders(88);
    fn(carInfo, carStock);
    printTableBorders(88);
}

//QSORT COMPARATIVE FUNCTIONS HERE for sorting by different fields, then used in qsort functions later
static int compareByCarInfoManuYearDesc(const void *a, const void *b) {
    return ((carInfoStruct *)b)->manufactureYear - ((carInfoStruct *)a)->manufactureYear;
}

static int compareByCarInfoManuYearAsc(const void *a, const void *b) {
    return ((carInfoStruct *)a)->manufactureYear - ((carInfoStruct *)b)->manufactureYear;
}

static int compareByCarInfoBatteryDesc(const void *a, const void *b) {
    return ((carInfoStruct *)b)->battery - ((carInfoStruct *)a)->battery;
}

static int compareByCarInfoBatteryAsc(const void *a, const void *b) {
    return ((carInfoStruct *)a)->battery - ((carInfoStruct *)b)->battery;
}

static int compareByCarInfoRangeDesc(const void *a, const void *b) {
    return ((carInfoStruct *)b)->range - ((carInfoStruct *)a)->range;
}

static int compareByCarInfoRangeAsc(const void *a, const void *b) {
    return ((carInfoStruct *)a)->range - ((carInfoStruct *)b)->range;
}

static int compareByCarInfoPriceDesc(const void *a, const void *b) {
    return ((carInfoStruct *)b)->price - ((carInfoStruct *)a)->price;
}

static int compareByCarInfoPriceAsc(const void *a, const void *b) {
    return ((carInfoStruct *)a)->price - ((carInfoStruct *)b)->price;
}

static int compareByCarStockLevelDesc(const void *a, const void *b) {
    return totalModelLevel((carStockStruct *)b)- totalModelLevel((carStockStruct *)a);
}

static int compareByCarStockLevelAsc(const void *a, const void *b) {
    return totalModelLevel((carStockStruct *)a)- totalModelLevel((carStockStruct *)b);
}

static int compareByCarInfoModelAsc(const void *a, const void *b) {
    return ((carInfoStruct *)a)->modelID - ((carInfoStruct *)b)->modelID;
}

static int compareByCarStockManuSalesTotalDesc(const void *a, const void *b) {
    return ((carStockStruct *)b)->manuModelRevenue - ((carStockStruct *)a)->manuModelRevenue;
}

static int compareByCarStockManuSalesTotalAsc(const void *a, const void *b) {
    return ((carStockStruct *)a)->manuModelRevenue - ((carStockStruct *)b)->manuModelRevenue;
}

static int compareByCarStockManuSalesUnitDesc(const void *a, const void *b) {
    return totalModelSold((carStockStruct *)b)- totalModelSold((carStockStruct *)a);
}

static int compareByCarStockManuSalesUnitAsc(const void *a, const void *b) {
    return totalModelSold((carStockStruct *)a)- totalModelSold((carStockStruct *)b);
}

static int compareByCarStockModelAsc(const void *a, const void *b) {
    return ((carStockStruct *)a)->modelID - ((carStockStruct *)b)->modelID;
}

static int compareBySalesSaleIDAsc(const void *a, const void *b) {
    return ((saleStruct *)a)->saleID - ((saleStruct *)b)->saleID;
}

static int compareBySalesSaleIDDesc(const void *a, const void *b) {
    return ((saleStruct *)b)->saleID - ((saleStruct *)a)->saleID;
}

static int compareBySalesCustomerNameAsc(const void *a, const void *b) {
    return strcmp(((saleStruct *)a)->customerName, ((saleStruct *)b)->customerName);
}

static int compareBySalesCustomerNameDesc(const void *a, const void *b) {
    return strcmp(((saleStruct *)b)->customerName, ((saleStruct *)a)->customerName);
}

static int compareBySaleCarBoughtAsc(const void *a, const void *b) {
    return ((saleStruct *)a)->modelID - ((saleStruct *)b)->modelID;
}

static int compareBySaleCarBoughtDesc(const void *a, const void *b) {
    return ((saleStruct *)b)->modelID - ((saleStruct *)a)->modelID;
}

static int compareBySalesSaleAmountAsc(const void *a, const void *b) {
    return ((saleStruct *)a)->carPrice - ((saleStruct *)b)->carPrice;
}

static int compareBySalesSaleAmountDesc(const void *a, const void *b) {
    return ((saleStruct *)b)->carPrice - ((saleStruct *)a)->carPrice;
}

static int compareBySalesDiscountGivenAsc(const void *a, const void *b) {
    return ((saleStruct *)a)->discountWorth - ((saleStruct *)b)->discountWorth;
}

static int compareBySalesDiscountGivenDesc(const void *a, const void *b) {
    return ((saleStruct *)b)->discountWorth - ((saleStruct *)a)->discountWorth;
}

static int compareBySalesExtendedWarrantyValueAsc(const void *a, const void *b) {
    return ((saleStruct *)a)->extendedWarranty - ((saleStruct *)b)->extendedWarranty;
}

static int compareBySalesExtendedWarrantyValueDesc(const void *a, const void *b) {
    return ((saleStruct *)b)->extendedWarranty - ((saleStruct *)a)->extendedWarranty;
}

static int compareBySalesTintedWindowValueAsc(const void *a, const void *b) {
    return ((saleStruct *)a)->carTint - ((saleStruct *)b)->carTint;
}

static int compareBySalesTintedWindowValueDesc(const void *a, const void *b) {
    return ((saleStruct *)b)->carTint - ((saleStruct *)a)->carTint;
}

static void orderByCarInfo(carInfoStruct *carInfo, const sortCompareFunction fn) {
    qsort(carInfo, MAX_CARS, sizeof(carInfoStruct), fn);
}

static void orderByCarStock(carStockStruct *carStock, const sortCompareFunction fn) {
    qsort(carStock, MAX_CARS, sizeof(carStockStruct), fn);
}

static void orderBySale(saleStruct *sale, const sortCompareFunction fn, const short saleNumber) {
    qsort(sale, saleNumber, sizeof(saleStruct), fn);
}

//UPDATE TOTALS HERE
//calculate the total for a single sale
static float saleTotal(const float *basicPrice, const float *warranty, const float *tint) {
    const float total = *basicPrice + *warranty + *tint;
    return total;
}

//calculate total number of car stock left
static unsigned short getTotalStockLeft(const carStockStruct *carStock) {
    unsigned short totalStockLeft = 0;
    for (const carStockStruct *cS = carStock; cS < carStock + MAX_CARS; cS++) {
        totalStockLeft += totalModelLevel(cS);
    }
    return totalStockLeft;
}

//calculate total number of cars sold
static unsigned short getTotalStockSold(const carStockStruct *carStock) {
    unsigned short totalStockSold = 0;
    for (const carStockStruct *cS = carStock; cS < carStock + MAX_CARS; cS++) {
        totalStockSold += totalModelSold(cS);
    }
    return totalStockSold;
}

//calculate total revenue for all manufacturers/models over all sales
static float getTotalCarRevenue(const carStockStruct *carStock) {
    float totalRevenue = 0.0f;
    for (const carStockStruct *cS = carStock; cS < carStock + MAX_CARS; cS++) {
        totalRevenue += cS->manuModelRevenue;
    }
    return totalRevenue;
}

//calculate the number of discounts given over all sales
static int getDiscountsGiven(const saleStruct *sale, const short saleNumber) {
    int discountsGiven = 0;
    for (const saleStruct *s = sale; s < sale + saleNumber; s++) {
        if (s->anyDiscount == IS_DISCOUNT) {
            discountsGiven += s->carsBought;
        }
    }
    return discountsGiven;
}

//calculate total value of all sale discounts given
static float getTotalDiscountValue(const saleStruct *sale, const short saleNumber) {
    int totalDiscountValue = 0;
    for (const saleStruct *s = sale; s < sale + saleNumber; s++) {
        totalDiscountValue += s->discountWorth;
    }
    return totalDiscountValue;
}

//calculate total number of a model stock regardless of model colour
static unsigned short totalModelLevel(const carStockStruct* cS) {
    int totalLevel = 0;
    for (int i = 0; i < MAX_COLOURS; i++) {
        totalLevel += cS->level[i];
    }
    return totalLevel;
}

//calculate total number of a model sold regardless of model colour
static unsigned short totalModelSold(const carStockStruct* cS) {
    int totalSold = 0;
    for (int i = 0; i < MAX_COLOURS; i++) {
        totalSold += cS->numberSold[i];
    }
    return totalSold;
}

//calculate total number of sales with an extended warranty
static int warrantiesSold(const saleStruct *sale, const short saleNumber) {
    int unitsSold = 0;
    for (const saleStruct *s = sale; s < sale + saleNumber; s++) {
        if (s->extendedWarranty > EFFECTIVELY_ZERO) {
            unitsSold += s->carsBought;
        }
    }
    return unitsSold;
}

//calculate total value of extended warranties bought
static float warrantiesValueSold(const saleStruct *sale, const short saleNumber) {
    float valueSold = 0;
    for (const saleStruct *s = sale; s < sale + saleNumber; s++) {
        valueSold += s->extendedWarranty;
    }
    return valueSold;
}

//calculate total number of sales with tinted windows
static int tintsSold(const saleStruct *sale, const short saleNumber) {
    int unitsSold = 0;
    for (const saleStruct *s = sale; s < sale + saleNumber; s++) {
        if (s->carTint > EFFECTIVELY_ZERO) {
            unitsSold += s->carsBought;
        }
    }
    return unitsSold;
}

//calculate total value of tinted windows bought
static float tintValueSold(const saleStruct *sale, const short saleNumber) {
    float valueSold = 0;
    for (const saleStruct *s = sale; s < sale + saleNumber; s++) {
        valueSold += s->carTint;
    }
    return valueSold;
}

//MAIN MENU HERE
//print main menu options
static void menu_printOptions() {
    printf("\nWelcome to Electric Future!");
    printf("\n\nMenu:");
    printf("\n%d. Buy", MENU_OPTION_BUY);
    printf("\n%d. Add review", MENU_OPTION_ADD_REVIEW);
    printf("\n%d. View stock", MENU_OPTION_VIEW_STOCK);
    printf("\n%d. View manufacturer sales", MENU_OPTION_VIEW_MANU_SALES);
    printf("\n%d. View customer sales data", MENU_OPTION_VIEW_CUS_SALES);
    printf("\n%d. View customer reviews", MENU_OPTION_VIEW_CUS_REVIEWS);
    printf("\n%d. Exit", MENU_OPTION_EXIT);
}

//ask user for their menu choice
static char menu_options(void) {
    int menuInput;
    menu_printOptions();
    int correctInput = FALSE;
    do {
        menuInput = validateInt();
        if (menuInput == MENU_OPTION_BUY || menuInput == MENU_OPTION_ADD_REVIEW || menuInput == MENU_OPTION_VIEW_STOCK || menuInput == MENU_OPTION_VIEW_MANU_SALES
            || menuInput == MENU_OPTION_VIEW_CUS_SALES || menuInput == MENU_OPTION_VIEW_CUS_REVIEWS || menuInput == MENU_OPTION_EXIT) {
            correctInput = TRUE;
        } else {
            printf("Invalid input, please try again. Menu options are %d, %d, %d, %d, %d, %d and %d.\n",
            MENU_OPTION_BUY, MENU_OPTION_ADD_REVIEW, MENU_OPTION_VIEW_STOCK, MENU_OPTION_VIEW_MANU_SALES, MENU_OPTION_VIEW_CUS_SALES, MENU_OPTION_VIEW_CUS_REVIEWS, MENU_OPTION_EXIT);
        }
    } while (correctInput == FALSE);
    printf("\n");
    return menuInput;
}

//review output before exiting/going back to the menu
static void pauseProgram(const char userMenuChoice) {
    if (userMenuChoice == MENU_OPTION_EXIT) {
        printf("\nPress Enter to exit.\n");
    } else {
        printf("\nPress Enter to return to the menu.\n");
    }
    //display until hit enter
    while (getchar() != '\n'){}
}

//BUY HERE
//function to check and print total stock levels. If no stock, user can return to menu or exit program
static int menu_buy_totalCarStock(const unsigned short available, short *userMenuChoice) {
    if (available > 0) {
        printf("There %s currently %d %s available for purchase.\n",
            (available == 1) ? "is" : "are", available, (available == 1) ? "car" : "cars");
        return 0;
    }
    printf("\nThere are no cars currently available for purchase.");
    if (getUserYesOrNo("\nDo you wish to exit the program? 'y' or 'n':") == YES) {
        *userMenuChoice = MENU_OPTION_EXIT;
        return 1;
    }
    return 1;
}

//if reach the maximum number of sales, don't try to do another one
static int menu_buy_maxSalesReached(const short saleNumber, short *userMenuChoice) {
    if (saleNumber == MAX_SALES) {
        printf("Maximum sales reached. Please contact the system administrator.\n");
        *userMenuChoice = MENU_OPTION_EXIT;
        return 1;
    } else {
        return 0;
    }
}

//function for getting customer age and checking they're old enough to buy a car or haven't typed a too big number by accident
static short customerAge(void) {
    do {
        printf("\nWhat's your age?");
        const int placeholderCustomerAge = validateInt();
        const int maxAge = 123, minAge = AGE_DISCOUNT_MIN; //oldest person ever 122 yrs, need to be 18 to buy car in uk
        if (placeholderCustomerAge < minAge) {
            printf("\nApologies, you need to be %d or older to legally buy a car in the UK.\n", AGE_DISCOUNT_MIN);
            return placeholderCustomerAge;
        } if (placeholderCustomerAge > maxAge) {
            printf("\nIt is highly unlikely that you are over %d years old, please retype your age again.\n", maxAge);
        } else {
            return placeholderCustomerAge;
        }
    } while(1);
}

//function printing current stock levels before user selecting model to view details for
static void menu_buy_currentStock(const carInfoStruct *carInfo, const carStockStruct *carStock) {
    //models in stock
    printf("\nThe car models currently available are:\n");
    const carStockStruct *cS = carStock;
    for (const carInfoStruct *cI = carInfo; cI < carInfo + MAX_CARS; cI++) {
        if (totalModelLevel(cS) > 0) {
            printf("%hd. %s %s\n", cI->modelID + 1, cI->manufacturer, cI->model);
        }
        cS++;
    }
    printf("0. None of these models.\n");
    //models out of stock
    cS = carStock;
    int carNotInStock = 0;
    for (const carInfoStruct *cI = carInfo; cI < carInfo + MAX_CARS; cI++) {
        if (totalModelLevel(cS) == 0) {
            carNotInStock++;
            if (carNotInStock == 1) {
                printf("\n\nOUT OF STOCK\n");
            }
            printf("%s %s\n", cI->manufacturer, cI->model);
        }
        cS++;
    }
}

//function to select model for purchase
static int menu_buy_selectCarToPurchase(const carInfoStruct *carInfo, const carStockStruct *carStock) {
    do {
        menu_buy_currentStock(carInfo, carStock);
        printf("\nWhich car would you like to view the details of?");
        short modelWanted = validateInt() - 1;
        if (modelWanted < NO_MODEL_WANTED || modelWanted > MAX_CARS - 1) {
            printf("\nThat is not a valid option, please select a number between 0 and 8.\n");
            continue;
        }
        if (modelWanted == NO_MODEL_WANTED) {
            return modelWanted;
        }
        const carInfoStruct *cI = &carInfo[modelWanted];
        const carStockStruct *cS = &carStock[modelWanted];
        const unsigned short totalLevel = totalModelLevel(cS);
        printf("\nCar: %s %s | Manufactured: %hu | Battery: %0.1fkWh | Range: up to %hu miles | Price: \x9C%.0f | Stock: %hu\n",
            cI->manufacturer, cI->model, cI->manufactureYear, cI->battery, cI->range, cI->price, totalLevel);
        if (totalLevel == 0) {
            printf("\nApologies, the %s %s is currently out of stock.", cI->manufacturer, cI->model);
            if (getUserYesOrNo("\nWould you like to purchase a different model? 'y' or 'n':") == NO) {
                modelWanted = NO_MODEL_WANTED;
                return modelWanted;
            }
            continue;
        }
        if (getUserYesOrNo("\nWould you like to buy this model? 'y' or 'n':") == YES) {
            return modelWanted;
        }
    } while(1);
}

//print the car colour options and the stock number for each, have the user choose the colour they want
static int menu_buy_chooseColour(const carStockStruct *cS) {
    do {
        printf("\nWhich colour car would you like to buy?\n");
        for (int i = 0; i < MAX_COLOURS; i++) {
            printf("%d. %-6s | In Stock: %hu\n", i + 1, menu_categoriseCarColour(i), cS->level[i]);
        }
        printf("0. None of these colours.\n");
        short actionToTake = 0;
        const int placeholderCarColour = validateInt();
        if (placeholderCarColour < 0 || placeholderCarColour > MAX_COLOURS) {
            printf("Please only enter whole numbers between 0 and 7.\n");
        } else if (placeholderCarColour == 0) {
            printf("You've asked to not buy any of the colours.\n");
            actionToTake = menu_buy_whereNext(3);
        } else if (cS->level[placeholderCarColour - 1] == 0) { //need placeholderCarColour - 1 for actual colour in enum
            printf("Sorry, there are currently no cars of this model and colour available.");
            actionToTake = menu_buy_whereNext(3);
        } else {
            return placeholderCarColour - 1;
        }
        switch(actionToTake) {
            case 1:
                return NO_MODEL_WANTED; //return to main menu
            case 2:
                return DIFFERENT_MODEL_WANTED; //return to choosing model part of buying
            case 3:
            default:
                break; //choose a different number of cars (start this function again)
        }
    } while (1);
}

//give the user options of what part of the buying process to go to if they can't buy the number of cars desired or selected 0 cars to buy
static int menu_buy_whereNext(const short optionLimit) {
    do {
        printf("1. Return to the main menu\n2. Buy a different model\n3. Buy a different car colour\n");
        if (optionLimit == 4) {
            printf("4. Buy a different number of cars\n");
        }
        const int actionToTake = validateInt();
        if (actionToTake < 1 || actionToTake > optionLimit) {
            printf("Please only enter numbers between 1 and %hd.\n", optionLimit);
        } else {
            return actionToTake;
        }
    } while (1);
}

//if the user says they want to buy 0 cars
static int menu_buy_handleNotWantingToBuy() {
    printf("\nYou have asked to buy no cars.\n");
    return menu_buy_whereNext(4);
}

//user wants to buy more cars than are available
static int menu_buy_handleNotEnoughCars(const short numberBoughtPlaceholder, const unsigned short stockLevel) {
    printf("\nYou've asked for %hd cars, but there %s %hu %s available for purchase.\n",
        numberBoughtPlaceholder, (stockLevel == 1) ? "is only" : "are only between 1 and", stockLevel, (stockLevel == 1) ? "car" : "cars");
    return menu_buy_whereNext(4);
}

//if the user is trying to buy too many cars, give them a choice about whether to carry on buying cars (but with different colour/model) or return to the main menu
static int menu_buy_handleWantingMoreThan5() {
    printf("\nTo buy more than 5 cars, please contact the sales team on 01234 567890.\n");
    return menu_buy_whereNext(4);
}

//user choose how many cars to buy
static short menu_buy_numberCarsWanted(const short numberOfColourWanted) {
    do {
        printf("\nHow many cars do you wish to purchase up to a maximum of 5?");
        const short carsBoughtPlaceholder = validateInt();
        short actionToTake = 0;
        if (carsBoughtPlaceholder == 0) {
            actionToTake = menu_buy_handleNotWantingToBuy();
        } else if (carsBoughtPlaceholder > numberOfColourWanted) {
            actionToTake = menu_buy_handleNotEnoughCars(carsBoughtPlaceholder, numberOfColourWanted);
        } else if (carsBoughtPlaceholder > 5) {
            actionToTake = menu_buy_handleWantingMoreThan5();
        } else {
            return carsBoughtPlaceholder;
        }
        switch(actionToTake) {
            case 1:
                return NO_MODEL_WANTED; //return to main menu
            case 2:
                return DIFFERENT_MODEL_WANTED; //return to choosing model part of buying
            case 3:
                return DIFFERENT_COLOUR_WANTED; //return to colour choosing
            case 4:
            default:
                break; //choose a different number of cars (start this function again)
              }
    } while (1);
}

//update various parts of the sale struct for the current sale with the placeholder values
static void menu_buy_updateSaleStructPostSale(saleStruct *s, const short saleNumber, const short numberBoughtPlaceholder, const short colourWanted, const float price, const short modelWanted) {
    s->saleID = saleNumber;
    s->carsBought = numberBoughtPlaceholder;
    s->carColour = colourWanted;
    s->carPrice = numberBoughtPlaceholder * price;
    s->modelID = modelWanted;
}

//record the sale date, saving it as a string now for easier printing elsewhere
static void menu_buy_recordPurchaseDate(char *date) {
    time_t rawTime;
    time(&rawTime);
    const struct tm *dateInfo = localtime(&rawTime);
    strftime(date, 80, "%d/%m/%y", dateInfo);
}

//check if the user is eligible for age/job based discount
static void menu_buy_decideIfDiscount(unsigned short *giveDiscount, float *discountWorth, float *saleCarPrice, const short customerAge) {
    //reset discount amount so switch statements aren't printed out incorrectly
    *giveDiscount = NO_DISCOUNT;
    if (getUserYesOrNo("\nDo you work in any of the following?\nEmergency Services, Health and Social Care, Education, Armed Forces or Prison Services? 'y' or 'n':") == YES) {
        *giveDiscount = JOB_DISCOUNT;
        *discountWorth = *saleCarPrice * JOB_DISCOUNT_PERCENT;
        *saleCarPrice *= (1.0f - JOB_DISCOUNT_PERCENT);
    } else if ((customerAge >= AGE_DISCOUNT_MIN) && (customerAge <= AGE_DISCOUNT_MAX)) {
        *giveDiscount = AGE_DISCOUNT;
        *discountWorth = *saleCarPrice * AGE_DISCOUNT_PERCENT;
        *saleCarPrice *= (1.0f - AGE_DISCOUNT_PERCENT);
    } else {
        *giveDiscount = NO_DISCOUNT;
    }
}

//decide which statement to print out to inform user if they get a discount and if so how much it is
static void menu_buy_switchPrintDiscountInfo(const unsigned short giveDiscount, saleStruct *s) {
    switch (giveDiscount) {
        case JOB_DISCOUNT:
            menu_buy_printDiscountInfo(JOB_DISCOUNT_PERCENT, "vital services", s);
        break;
        case AGE_DISCOUNT:
            menu_buy_printDiscountInfo(AGE_DISCOUNT_PERCENT, "young persons", s);
        break;
        case NO_DISCOUNT:
            menu_buy_printDiscountInfo(FALSE, "", s);
        break;
        default:
            printf("\nOops. Something went wrong.\n");
    }
}

//specific print statements on if the user gets a discount and if so how much it is
static void menu_buy_printDiscountInfo(const float discountPercent, const char *discountType, saleStruct *s) {
    if (discountPercent > EFFECTIVELY_ZERO) {
        s->discountPercent = discountPercent * 100.0f;
        s->anyDiscount = IS_DISCOUNT;
        printf("\nYou get a %.0f%% %s discount.\n", s->discountPercent, discountType);
    } else {
        s->anyDiscount = NO_DISCOUNT;
        printf("\nYou do not get a discount.\n");
    }
}

//give the customer the option to add an extended warranty to their purchase and add the cost to the sale struct
static void menu_buy_extendedWarranty(const char *manufacturer, const char *model, const float price, float *warranty, const short carsBought) {
    printf("\nAn Extended Warranty for the %s %s costs \x9C%.2f per car for 7 years of coverage.\n", manufacturer, model, price*WARRANTY_COST);
    if (getUserYesOrNo("Do you want to add an Extended Warranty to your purchase? 'y' or 'n':") == YES) {
        *warranty = price * WARRANTY_COST * (float)carsBought;
    } else {
        *warranty = 0.0;
    }
}

//give the customer the option to add tinted windows to their purchase and add the cost to the sale struct
static void menu_buy_tintWindows(const char *manufacturer, const char *model, const float price, float *tint, const short carsBought) {
    printf("\n20%% Tinted Windows for the %s %s costs \x9C%.2f per car.\n", manufacturer, model, price*TINT_COST);
    if (getUserYesOrNo("Do you want to add Tinted Windows to your purchase? 'y' or 'n':") == 1) {
        *tint = price * TINT_COST * (float)carsBought;
    } else {
        *tint = 0.0;
    }
}

//ask for use rating part of review (number 0-5)
static int menu_buy_getCustomerRating(void) {
    printf("\nHow would you rate the service between 0 and 5?");
    int correctInput = FALSE;
    int userRating = -1;
    do {
        const int placeholderRating = validateInt();
        if (placeholderRating < 0 || placeholderRating > 5) {
            printf("Please only enter whole numbers between 0 and 5.");
        } else {
            correctInput = TRUE;
            userRating = placeholderRating;
        }
    } while (correctInput == FALSE);
    return userRating;
}

//leaving a review is optional so check if the user wants to add one and store rating/feedback either way
static void menu_buy_customerLeaveReview(short *rating, char *feedback) {
    if (getUserYesOrNo("\nWould you like to leave a review? 'y' or 'n':") == YES) {
        *rating = menu_buy_getCustomerRating();
        strncpy(feedback, getCustomerText("Written feedback on how you found the service, please keep this to under 200 characters: ", "feedback"), MAX_STRING_LENGTH);
    } else {
        *rating = -1; //minus 1 for no customer entered rating
        strcpy(feedback, ".");
    }
}

//update the stock struct based on the sale
static void menu_buy_updateStockPostSale(const short stockBought, const float saleCarPrice, unsigned short *stockLevel, unsigned short *stockSold, float *manufacturerRevenue) {
    *stockLevel -= stockBought;
    *stockSold += stockBought;
    *manufacturerRevenue += saleCarPrice;
}

//print out a summary of the sale for the user at the end. If/else for the various optional extra combos with some ternary operators for grammar
static void menu_buy_printSaleSummary(const unsigned short stockLevel, const char *manufacturer, const char *model, const saleStruct *s) {
    printf("\nThank you :)\n");
    const float total = saleTotal(&s->carPrice, &s->extendedWarranty, &s->carTint);
    if (s->extendedWarranty > EFFECTIVELY_ZERO && s->carTint > EFFECTIVELY_ZERO) {
        printf("You have bought %d %s %s %s%s for \x9C%.2f, including an Extended Warranty for \x9C%.2f and Tinted Windows for \x9C%.2f, on %s. Your sale number is %d.\n\n",
            s->carsBought, menu_categoriseCarColour(s->carColour), manufacturer, model, (s->carsBought == 1) ? "" : "s", total, s->extendedWarranty, s->carTint, s->date, s->saleID);
    } else if (s->extendedWarranty > EFFECTIVELY_ZERO) {
        printf("You have bought %d %s %s %s%s for \x9C%.2f, including an Extended Warranty for \x9C%.2f, on %s. Your sale number is %d.\n\n",
            s->carsBought, menu_categoriseCarColour(s->carColour), manufacturer, model, (s->carsBought == 1) ? "" : "s", total, s->extendedWarranty, s->date, s->saleID);
    } else if (s->carTint > EFFECTIVELY_ZERO) {
        printf("You have bought %d %s %s %s%s for \x9C%.2f, including Tinted Windows for \x9C%.2f, on %s. Your sale number is %d.\n\n",
            s->carsBought, menu_categoriseCarColour(s->carColour), manufacturer, model, (s->carsBought == 1) ? "" : "s", total, s->carTint, s->date, s->saleID);
    } else {
        printf("You have bought %d %s %s %s%s for \x9C%.2f on %s. Your sale number is %d.\n\n",
            s->carsBought, menu_categoriseCarColour(s->carColour), manufacturer, model, (s->carsBought == 1) ? "" : "s", total, s->date, s->saleID);
    }
    printf("There %s %hu %s %s %s%s left.\n", (stockLevel == 1) ? "is" : "are", stockLevel, menu_categoriseCarColour(s->carColour), manufacturer, model, (stockLevel == 1) ? "" : "s");
}

//choose car colour, number of cars and optional extras
static int menu_buy_askCarsWantedThenBuy(carStockStruct *cS, saleStruct *s, const carInfoStruct *cI, const short saleNumber, const short modelWanted) {
    short colourWanted = DIFFERENT_COLOUR_WANTED;
    short carsBoughtPlaceholder;
    do {
        colourWanted = menu_buy_chooseColour(cS);
        if (colourWanted == DIFFERENT_MODEL_WANTED || colourWanted == NO_MODEL_WANTED) {
            return colourWanted;
        }
        carsBoughtPlaceholder = menu_buy_numberCarsWanted(cS->level[colourWanted]);
        if (carsBoughtPlaceholder == NO_MODEL_WANTED || carsBoughtPlaceholder == DIFFERENT_MODEL_WANTED) {
            return carsBoughtPlaceholder;// - go back to menu_buy_chooseModel() and either choose a different model or end the sale
        } else if (carsBoughtPlaceholder == DIFFERENT_COLOUR_WANTED) {
            carsBoughtPlaceholder = DIFFERENT_COLOUR_WANTED;
            colourWanted = DIFFERENT_COLOUR_WANTED;
        } else if (carsBoughtPlaceholder > 0) {
            break;
        }
    } while (1);
    unsigned short giveDiscount = NO_DISCOUNT;
    menu_buy_updateSaleStructPostSale(s, saleNumber, carsBoughtPlaceholder, colourWanted, cI->price, modelWanted);
    menu_buy_recordPurchaseDate(s->date);
    menu_buy_decideIfDiscount(&giveDiscount, &s->discountWorth, &s->carPrice, s->customerAge);
    menu_buy_switchPrintDiscountInfo(giveDiscount, s);
    menu_buy_extendedWarranty(cI->manufacturer, cI->model, cI->price, &s->extendedWarranty, s->carsBought);
    menu_buy_tintWindows(cI->manufacturer, cI->model, cI->price, &s->carTint, s->carsBought);
    menu_buy_updateStockPostSale(s->carsBought, s->carPrice, &cS->level[colourWanted], &cS->numberSold[colourWanted], &cS->manuModelRevenue);
    menu_buy_printSaleSummary(cS->level[colourWanted], cI->manufacturer, cI->model, s);
    menu_buy_customerLeaveReview(&s->rating, s->feedback);
    return 1;// - successful sale
}

//choose a car model, then go through number and colour with option to return to choosing model if change mind (this is mainly a separate function to save indentation in the main buying function below)
static int menu_buy_chooseModel(carStockStruct *carStock, const carInfoStruct *carInfo, saleStruct *s, const short saleNumber) {
    short modelWanted;
    do {
        modelWanted = menu_buy_selectCarToPurchase(carInfo, carStock);
        if (modelWanted != NO_MODEL_WANTED) {
            const int numberCarsWanted = menu_buy_askCarsWantedThenBuy(&carStock[modelWanted], s, &carInfo[modelWanted], saleNumber, modelWanted);
            if (numberCarsWanted == NO_MODEL_WANTED) {
                return 0;
            } else if (numberCarsWanted == 1) {
                return 1;
            }
        }
    } while (modelWanted != NO_MODEL_WANTED); //do while so if the user decides to not buy this model they can choose a different model rather than going back to the main menu and entering name and age again
    return modelWanted;
}

//main buying function, it calls the above 2 functions that call most other function to do most things
static int menu_buyCar(carStockStruct *carStock, const carInfoStruct *carInfo, saleStruct *s, const short saleNumber, short *userMenuChoice) {
    const unsigned short totalStockLeft = getTotalStockLeft(carStock);
    if (menu_buy_totalCarStock(totalStockLeft, userMenuChoice) != 1 && menu_buy_maxSalesReached(saleNumber, userMenuChoice) != 1) {
        strncpy(s->customerName, getCustomerText("What's your name?: ", "name"), sizeof(s->customerName));
        //only editing to name is changing it all to uppercase for alphabetical sorting when viewing customer sales
        for (int i = 0; s->customerName[i] != '\0'; i++) {
            s->customerName[i] = toupper(s->customerName[i]);
        }
        s->customerAge = customerAge();
        if (s->customerAge >= AGE_DISCOUNT_MIN) {
            return menu_buy_chooseModel(carStock, carInfo, s, saleNumber);
        }
    }
    return 0;
}

//LEAVE REVIEW HERE
//allow a user to come back after the sale and update with their review
static void menu_review_leaveLater(saleStruct *sale, const short saleNumber) {
    if (saleNumber > 0) { //only allow this option when there's been sales
        printf("What was your sale number?");
        int editSaleNumber;
        //check they're giving a valid sale number
        do {
            editSaleNumber = validateInt();
            if (editSaleNumber <= saleNumber) {
                break;
            }
            printf("\nApologies, there hasn't been a sale with number %d yet, please check your sale number and try again.", editSaleNumber);
        } while (1);
        saleStruct *s = &sale[editSaleNumber];
        //if there is already a review, check they do actually want to change it
        if (s->rating != -1) {
            const char *rating = printStarRating(s->rating);
            printf("\nReview currently: %s %s\n", rating, s->feedback);
            if (getUserYesOrNo("\nWould you like to change this review? 'y' or 'n':") == NO) {
                return;
            }
        }
        //if no review they can go ahead and add one
        s->rating = menu_buy_getCustomerRating();
        strncpy(s->feedback, getCustomerText("Written feedback on how you found the service, please keep this to under 200 characters: ", "feedback"), MAX_STRING_LENGTH);
    } else {
        printf("No sales have been made yet to add or edit reviews for.\n");
    }
}

//VIEW STOCK HERE
//print out ordering options for viewing the stock table
static void menu_stock_printStockViewOptions() {
    printf("How would you like to view the car stock?\n");
    printf("1. Manufacture year, descending\n");
    printf("2. Manufacture year, ascending\n");
    printf("3. Battery, descending\n");
    printf("4. Battery, ascending\n");
    printf("5. Range, descending\n");
    printf("6. Range, ascending\n");
    printf("7. Price, descending\n");
    printf("8. Price, ascending\n");
    printf("9. Stock level, descending\n");
    printf("10. Stock level, ascending\n");
    printf("0. No preference\n");
}

//print title and header of stock table
static void menu_stock_printTitleAndHeader() {
    printf("\n");
    printf("Overall Stock\n");
    printTableBorders(90);
    printf("* Car%18c | Stock | Manufactured | Battery%c | Range%10c | Price%5c *\n", ' ', ' ', ' ', ' ');
    printTableBorders(90);
}

//print out the stock table when user wants to order by part of the carInfo struct
static void menu_stock_printByCarInfo(const carInfoStruct *carInfo, const carStockStruct *carStock) {
    for (const carInfoStruct* cI = carInfo; cI < carInfo + MAX_CARS; cI++) {
        char carName[CONCAT_SHORT_STRING_LENGTH];
        strncpy(carName, concatCarName(cI->manufacturer, cI->model), sizeof(carName));
        char bufferPrice[SHORT_STRING_LENGTH];
        sprintf(bufferPrice, "\x9C%.2f", cI->price);
        printf("* %-21s | %5hu | %12hu | %5.1fkWh | up to %hu miles | %10s *\n",
            carName, totalModelLevel(&carStock[cI->modelID]), cI->manufactureYear, cI->battery, cI->range, bufferPrice);
    }
    printTableBorders(90);
    printf("\n");
}

//prints stock level of colours when sorted by CarInfoStruct
static void menu_stock_printColourOptionsStockByCarInfo(const carInfoStruct *carInfo, const carStockStruct *carStock) {
    for (const carInfoStruct* cI = carInfo; cI < carInfo + MAX_CARS; cI++) {
        for (const carStockStruct *cS = carStock; cS < carStock + MAX_CARS; cS++) {
            if (cS->modelID == cI->modelID) {
                char carName[CONCAT_SHORT_STRING_LENGTH];
                strncpy(carName, concatCarName(cI->manufacturer, cI->model), sizeof(carName));
                //if adding additional colours they need adding to this part, and printTableBorder widths need changing
                printf("* %-21s | %6hu | %6hu | %6hu | %6hu | %6hu | %6hu | %6hu *\n",
                    carName, cS->level[GREY], cS->level[BLACK], cS->level[WHITE], cS->level[BLUE], cS->level[RED], cS->level[SILVER], cS->level[GREEN]);
            }
        }
    }
}

//print out the stock table when user wants to order by part of the carStock struct
static void menu_stock_printByCarStock(const carInfoStruct *carInfo, const carStockStruct *carStock) {
    for (const carStockStruct *cS = carStock; cS < carStock + MAX_CARS; cS++) {
        const carInfoStruct *cI = &carInfo[cS->modelID];
        char carName[CONCAT_SHORT_STRING_LENGTH];
        strncpy(carName, concatCarName(cI->manufacturer, cI->model), sizeof(carName));
        char bufferPrice[SHORT_STRING_LENGTH];
        sprintf(bufferPrice, "\x9C%.2f", cI->price);
        printf("* %-21s | %5hu | %12hu | %5.1fkWh | up to %hu miles | %10s *\n",
            carName, totalModelLevel(cS), cI->manufactureYear, cI->battery, cI->range, bufferPrice);
    }
    printTableBorders(90);
}

//prints stock level of colours when sorted by CarStockStruct
static void menu_stock_printColourOptionsStockByCarStock(const carInfoStruct *carInfo, const carStockStruct *carStock) {
    for (const carStockStruct *cS = carStock; cS < carStock + MAX_CARS; cS++) {
        const carInfoStruct *cI = &carInfo[cS->modelID];
        char carName[CONCAT_SHORT_STRING_LENGTH];
        strncpy(carName, concatCarName(cI->manufacturer, cI->model), sizeof(carName));
        //if adding additional colours they need adding to this part, and printTableBorder widths need changing
        printf("* %-21s | %6hu | %6hu | %6hu | %6hu | %6hu | %6hu | %6hu *\n",
            carName, cS->level[GREY], cS->level[BLACK], cS->level[WHITE], cS->level[BLUE], cS->level[RED], cS->level[SILVER], cS->level[GREEN]);
    }
}

//main stock function where the table is printed based on the users preferred ordering
static void menu_stock_viewStock(carStockStruct *carStock, carInfoStruct *carInfo) {
    if (getTotalStockLeft(carStock) > 0) {
        menu_stock_printStockViewOptions();
        const short orderPreference = menu_orderPreference(10);
        printf("\nCar Stock\n");
        menu_stock_printTitleAndHeader();
        switch(orderPreference) {
            case 2:
                orderByCarInfo(carInfo, compareByCarInfoManuYearAsc);
                menu_stock_printByCarInfo(carInfo, carStock);
                menu_printColourStock(carInfo, carStock, menu_stock_printColourOptionsStockByCarInfo);
                orderByCarInfo(carInfo, compareByCarInfoModelAsc);
                break;
            case 3:
                orderByCarInfo(carInfo, compareByCarInfoBatteryDesc);
                menu_stock_printByCarInfo(carInfo, carStock);
                menu_printColourStock(carInfo, carStock, menu_stock_printColourOptionsStockByCarInfo);
                orderByCarInfo(carInfo, compareByCarInfoModelAsc);
                break;
            case 4:
                orderByCarInfo(carInfo, compareByCarInfoBatteryAsc);
                menu_stock_printByCarInfo(carInfo, carStock);
                menu_printColourStock(carInfo, carStock, menu_stock_printColourOptionsStockByCarInfo);
                orderByCarInfo(carInfo, compareByCarInfoModelAsc);
                break;
            case 5:
                orderByCarInfo(carInfo, compareByCarInfoRangeDesc);
                menu_stock_printByCarInfo(carInfo, carStock);
                menu_printColourStock(carInfo, carStock, menu_stock_printColourOptionsStockByCarInfo);
                orderByCarInfo(carInfo, compareByCarInfoModelAsc);
                break;
            case 6:
                orderByCarInfo(carInfo, compareByCarInfoRangeAsc);
                menu_stock_printByCarInfo(carInfo, carStock);
                menu_printColourStock(carInfo, carStock, menu_stock_printColourOptionsStockByCarInfo);
                orderByCarInfo(carInfo, compareByCarInfoModelAsc);
                break;
            case 7:
                orderByCarInfo(carInfo, compareByCarInfoPriceDesc);
                menu_stock_printByCarInfo(carInfo, carStock);
                menu_printColourStock(carInfo, carStock, menu_stock_printColourOptionsStockByCarInfo);
                orderByCarInfo(carInfo, compareByCarInfoModelAsc);
                break;
            case 8:
                orderByCarInfo(carInfo, compareByCarInfoPriceAsc);
                menu_stock_printByCarInfo(carInfo, carStock);
                menu_printColourStock(carInfo, carStock, menu_stock_printColourOptionsStockByCarInfo);
                orderByCarInfo(carInfo, compareByCarInfoModelAsc);
                break;
            case 9:
                orderByCarStock(carStock, compareByCarStockLevelDesc);
                menu_stock_printByCarStock(carInfo, carStock);
                menu_printColourStock(carInfo, carStock, menu_stock_printColourOptionsStockByCarStock);
                orderByCarStock(carStock, compareByCarStockModelAsc);
                break;
            case 10:
                orderByCarStock(carStock, compareByCarStockLevelAsc);
                menu_stock_printByCarStock(carInfo, carStock);
                menu_printColourStock(carInfo, carStock, menu_stock_printColourOptionsStockByCarStock);
                orderByCarStock(carStock, compareByCarStockModelAsc);
                break;
            case 0:
            case 1:
            default: // default is by manufacturer year in descending order per assessment brief
                orderByCarInfo(carInfo, compareByCarInfoManuYearDesc);
                menu_stock_printByCarInfo(carInfo, carStock);
                menu_printColourStock(carInfo, carStock, menu_stock_printColourOptionsStockByCarInfo);
                orderByCarInfo(carInfo, compareByCarInfoModelAsc);
        }
    } else {
        printf("No stock remaining.\n");
    }
}

//MANUFACTURER SALES HERE
//print the options for orders to view manu sales
static void menu_manu_choosePrintOrder() {
    printf("How would you like to view the manufacturer sales?\n");
    printf("1. Revenue, descending\n");
    printf("2. Revenue, ascending\n");
    printf("3. Units sold, descending\n");
    printf("4. Units sold, ascending\n");
    printf("0. No preference\n");
}

//print the table
static void menu_manu_printByCarStock(const carStockStruct *carStock, const carInfoStruct *carInfo) {
    printf("\n");
    printTableBorders(62);
    printf("* Manufacturer | Model%9c | Units Sold | Revenue%6c *\n", ' ', ' ');
    printTableBorders(62);
    for (const carStockStruct *cS = carStock; cS < carStock + MAX_CARS; cS++) {
        const carInfoStruct *cI = &carInfo[cS->modelID];
        char bufferRevenue[SHORT_STRING_LENGTH];
        sprintf(bufferRevenue, "\x9C%.2f", cS->manuModelRevenue);
        printf("* %-12s | %-14s | %10d | %13s *\n", cI->manufacturer, cI->model, totalModelSold(cS), bufferRevenue);
    }
    printTableBorders(62);
}

//prints number sold of colours when sorted by CarStockStruct
static void menu_manu_printColourOptions(const carInfoStruct *carInfo, const carStockStruct *carStock) {
    for (int i = 0; i < MAX_CARS; i++) {
        const carStockStruct *cS = &carStock[i];
        char carName[CONCAT_SHORT_STRING_LENGTH];
        const carInfoStruct *cI = &carInfo[cS->modelID];
        strncpy(carName, concatCarName(cI->manufacturer, cI->model), sizeof(carName));
        //if adding additional colours they need adding to this part, and printTableBorder widths need changing
        printf("* %-21s | %6hu | %6hu | %6hu | %6hu | %6hu | %6hu | %6hu *\n",
            carName, cS->numberSold[GREY], cS->numberSold[BLACK], cS->numberSold[WHITE], cS->numberSold[BLUE], cS->numberSold[RED], cS->numberSold[SILVER], cS->numberSold[GREEN]);
    }
}

//main manu sales function with sorting, printing and resorting for each order choice
static void menu_manu_viewManuSales(const carInfoStruct *carInfo, carStockStruct *carStock) {
    if (getTotalStockSold(carStock) > 0) {
        menu_manu_choosePrintOrder();
        const short orderPreference = menu_orderPreference(4);
        printf("\nManufacturer Sales\n");
        switch (orderPreference) {
            case 2:
                orderByCarStock(carStock, compareByCarStockManuSalesTotalAsc);
                menu_manu_printByCarStock(carStock, carInfo);
                menu_printColourStock(carInfo, carStock, menu_manu_printColourOptions);
                orderByCarStock(carStock, compareByCarStockModelAsc);
                break;
            case 3:
                orderByCarStock(carStock, compareByCarStockManuSalesUnitDesc);
                menu_manu_printByCarStock(carStock, carInfo);
                menu_printColourStock(carInfo, carStock, menu_manu_printColourOptions);
                orderByCarStock(carStock, compareByCarStockModelAsc);
                break;
            case 4:
                orderByCarStock(carStock, compareByCarStockManuSalesUnitAsc);
                menu_manu_printByCarStock(carStock, carInfo);
                menu_printColourStock(carInfo, carStock, menu_manu_printColourOptions);
                orderByCarStock(carStock, compareByCarStockModelAsc);
                break;
            case 0:
            case 1:
            default: // default is by total sale amount in descending order per assessment brief
                orderByCarStock(carStock, compareByCarStockManuSalesTotalDesc);
                menu_manu_printByCarStock(carStock, carInfo);
                menu_printColourStock(carInfo, carStock, menu_manu_printColourOptions);
                orderByCarStock(carStock, compareByCarStockModelAsc);
        }
    } else {
        printf("No sales yet.\n");
    }
}

//CUSTOMER SALES HERE
//print out ordering options for viewing customer sales
static void menu_customer_printOrderingOptions() {
    printf("How would you like to view the sales data?\n");
    printf("1. Sale number, ascending\n");
    printf("2. Sale number, descending\n");
    printf("3. Customer name, ascending\n");
    printf("4. Customer name, descending\n");
    printf("5. Car bought, ascending\n");
    printf("6. Car bought, descending\n");
    printf("7. Sale amount, ascending\n");
    printf("8. Sale amount, descending\n");
    printf("9. Discount value, ascending\n");
    printf("10. Discount value, descending\n");
    printf("11. Extended warranty value, ascending\n");
    printf("12. Extended warranty value, descending\n");
    printf("13. Tinted window value, ascending\n");
    printf("14. Tinted window value, descending\n");
    printf("0. No preference\n");
}

//print a table with individual sale information
static void menu_customer_printIndividual(const saleStruct *sale, const carInfoStruct *carInfo, const short saleNumber) {
    printf("\n");
    //when running in clion the (default) maximum width before print would run over to a new line is 119 characters so chose this to keep output looking nicer
    printTableBorders(119);
    printf("* Sale%c | Date%4c | Customer%7c | Manufacturer%c | Car%3c | Cars%2c | Sale%6c | Discount%c | Extended%c | Tinted%c *\n", ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ');
    printf("* Index | DD/MM/YY | Name%11c | + Model%6c | Colour | Bought | Amount%4c | Value%4c | Warranty%c | Windows *\n", ' ', ' ', ' ', ' ', ' ');
    printTableBorders(119);
    for (const saleStruct *s = sale; s < sale + saleNumber; s++) {
        const carInfoStruct *cI = &carInfo[s->modelID];

        //convert floats to strings with £ at the start to keep these columns right aligned
        char shortCustomerName[16];
        strncpy(shortCustomerName, shortenCustomerName(s->customerName), sizeof(shortCustomerName));
        char bufferDiscountValue[SHORT_STRING_LENGTH];
        strncpy(bufferDiscountValue, printValueOrNA(s->discountWorth), sizeof(bufferDiscountValue));
        char bufferWarrantyValue[SHORT_STRING_LENGTH];
        strncpy(bufferWarrantyValue, printValueOrNA(s->extendedWarranty), sizeof(bufferWarrantyValue));
        char bufferTintValue[SHORT_STRING_LENGTH];
        strncpy(bufferTintValue, printValueOrNA(s->carTint), sizeof(bufferTintValue));
        const float saleAmount = saleTotal(&s->carPrice, &s->extendedWarranty, &s->carTint);
        char bufferSaleValue[SHORT_STRING_LENGTH];
        strncpy(bufferSaleValue, printValueOrNA(saleAmount), sizeof(bufferSaleValue));

        printf("* %5d | %-6s | %-15s | %-13s | %-6s | %6d |%11s |%10s |%10s |%8s *\n",
            s->saleID, s->date, shortCustomerName, cI->manufacturer, menu_categoriseCarColour(s->carColour), s->carsBought, bufferSaleValue, bufferDiscountValue, bufferWarrantyValue, bufferTintValue);
        printf("* %5c | %8c | %15c | %-13s | %6c | %6c |%11c |%10c |%10c |%8c *\n", ' ', ' ', ' ', cI->model, ' ', ' ', ' ', ' ', ' ', ' ');
    }
    printTableBorders(119);
}

//print table summarising the totals from sales (quantity and values)
static void menu_customer_printTotals(const short saleNumber, const saleStruct *sale, const carStockStruct *carStock) {
    const unsigned short totalStockSold = getTotalStockSold(carStock);
    const int discountsGiven = getDiscountsGiven(sale, saleNumber);

    //sprintf all these to keep the £ symbol attached to the values on the right-hand side of the columns
    const float carRevenue = getTotalCarRevenue(carStock);
    char totalCarRevenue[SHORT_STRING_LENGTH];
    sprintf(totalCarRevenue, "\x9C%.2f", carRevenue);

    const float discountValue = getTotalDiscountValue(sale, saleNumber);
    char totalDiscountValue[SHORT_STRING_LENGTH];
    sprintf(totalDiscountValue, "\x9C%.2f", discountValue);

    const float warrantyValues = warrantiesValueSold(sale, saleNumber);
    char totalWarrantyVales[SHORT_STRING_LENGTH];
    sprintf(totalWarrantyVales, "\x9C%.2f", warrantyValues);

    const float tintValues = tintValueSold(sale, saleNumber);
    char totalTintValue[SHORT_STRING_LENGTH];
    sprintf(totalTintValue, "\x9C%.2f", tintValues);

    const float companyRevenue = carRevenue + warrantiesValueSold(sale, saleNumber) + tintValueSold(sale, saleNumber);
    char totalCompanyRevenue[SHORT_STRING_LENGTH];
    sprintf(totalCompanyRevenue, "\x9C%.2f", companyRevenue);

    printf("\nTotals\n");
    printTableBorders(104);
    printf("* %10c | Sales%8c | Cars%11c | Discounts%5c | Extended Warranties | Tinted Windows *\n", ' ', ' ', ' ', ' ');
    printTableBorders(104);
    printf("* Units Sold | %13d | %15d | %14d | %19d | %14d *\n", saleNumber, totalStockSold, discountsGiven, warrantiesSold(sale, saleNumber), tintsSold(sale, saleNumber));
    printf("* Value %4c | %13s | %15s | %14s | %19s | %14s *\n", ' ', totalCompanyRevenue, totalCarRevenue, totalDiscountValue, totalWarrantyVales, totalTintValue);
    printTableBorders(104);
}

//main customer sales function where the tables are printed based on the users preferred ordering for individual
static void menu_customer_viewCustomerSales(const short saleNumber, const carInfoStruct *carInfo, saleStruct *sale, const carStockStruct *carStock) {
    if (saleNumber > 0) {
        menu_customer_printOrderingOptions();
        const short orderPreference = menu_orderPreference(14);
        printf("Customer Sales\n");
        switch (orderPreference) {
            case 2:
                orderBySale(sale, compareBySalesSaleIDDesc, saleNumber);
                menu_customer_printIndividual(sale, carInfo, saleNumber);
                orderBySale(sale, compareBySalesSaleIDAsc, saleNumber);
                break;
            case 3:
                orderBySale(sale, compareBySalesCustomerNameAsc, saleNumber);
                menu_customer_printIndividual(sale, carInfo, saleNumber);
                orderBySale(sale, compareBySalesSaleIDAsc, saleNumber);
                break;
            case 4:
                orderBySale(sale, compareBySalesCustomerNameDesc, saleNumber);
                menu_customer_printIndividual(sale, carInfo, saleNumber);
                orderBySale(sale, compareBySalesSaleIDAsc, saleNumber);
                break;
            case 5:
                orderBySale(sale, compareBySaleCarBoughtAsc, saleNumber);
                menu_customer_printIndividual(sale, carInfo, saleNumber);
                orderBySale(sale, compareBySalesSaleIDAsc, saleNumber);
                break;
            case 6:
                orderBySale(sale, compareBySaleCarBoughtDesc, saleNumber);
                menu_customer_printIndividual(sale, carInfo, saleNumber);
                orderBySale(sale, compareBySalesSaleIDAsc, saleNumber);
                break;
            case 7:
                orderBySale(sale, compareBySalesSaleAmountAsc, saleNumber);
                menu_customer_printIndividual(sale, carInfo, saleNumber);
                orderBySale(sale, compareBySalesSaleIDAsc, saleNumber);
                break;
            case 8:
                orderBySale(sale, compareBySalesSaleAmountDesc, saleNumber);
                menu_customer_printIndividual(sale, carInfo, saleNumber);
                orderBySale(sale, compareBySalesSaleIDAsc, saleNumber);
                break;
            case 9:
                orderBySale(sale, compareBySalesDiscountGivenAsc, saleNumber);
                menu_customer_printIndividual(sale, carInfo, saleNumber);
                orderBySale(sale, compareBySalesSaleIDAsc, saleNumber);
                break;
            case 10:
                orderBySale(sale, compareBySalesDiscountGivenDesc, saleNumber);
                menu_customer_printIndividual(sale, carInfo, saleNumber);
                orderBySale(sale, compareBySalesSaleIDAsc, saleNumber);
                break;
            case 11:
                orderBySale(sale, compareBySalesExtendedWarrantyValueAsc, saleNumber);
                menu_customer_printIndividual(sale, carInfo, saleNumber);
                orderBySale(sale, compareBySalesSaleIDAsc, saleNumber);
                break;
            case 12:
                orderBySale(sale, compareBySalesExtendedWarrantyValueDesc, saleNumber);
                menu_customer_printIndividual(sale, carInfo, saleNumber);
                orderBySale(sale, compareBySalesSaleIDAsc, saleNumber);
                break;
            case 13:
                orderBySale(sale, compareBySalesTintedWindowValueAsc, saleNumber);
                menu_customer_printIndividual(sale, carInfo, saleNumber);
                orderBySale(sale, compareBySalesSaleIDAsc, saleNumber);
                break;
            case 14:
                orderBySale(sale, compareBySalesTintedWindowValueDesc, saleNumber);
                menu_customer_printIndividual(sale, carInfo, saleNumber);
                orderBySale(sale, compareBySalesSaleIDAsc, saleNumber);
                break;
            case 0:
            case 1:
            default:
                //no ordering needed as the default order for the struct is saleIdAsc
                menu_customer_printIndividual(sale, carInfo, saleNumber);
        }
        menu_customer_printTotals(saleNumber, sale, carStock);
    } else {
        printf("No sales yet.\n");
    }
}

//VIEW REVIEWS HERE
//when there are reviews, print them out
static void menu_reviews_print(const short saleNumber, const carInfoStruct *carInfo, const carStockStruct *carStock, const saleStruct *sale) {
    //grouping reviews by car model
    for (int i = 0; i < MAX_CARS; i++) {
        if (totalModelSold(&carStock[i]) > 0) {
            char carName[CONCAT_SHORT_STRING_LENGTH];
            strncpy(carName, concatCarName(carInfo[i].manufacturer, carInfo[i].model), sizeof(carName));
            printf("\nManufacturer and Model: %s \n", carName);
            int modelReviews = 0;
            for (const saleStruct *s = sale; s < sale + saleNumber; s++) {
                if (s->modelID == i && s->rating != -1 && strlen(s->feedback) > 0) {
                    modelReviews++;
                    const char *customerName = shortenCustomerName(s->customerName);
                    const char *rating = printStarRating(s->rating);
                    printf("Customer Name: %-15s | Rating: %s | Feedback: %s\n", customerName, rating, s->feedback);
                }
            }
            if (modelReviews == 0) {
                printf("No customer reviews yet for purchases.\n");
            }
        }
    }
}

//main function for printing the reviews
static void menu_reviews_viewReviews(const short saleNumber, const carInfoStruct *carInfo, const carStockStruct *carStock, const saleStruct *sale) {
    printf("\nCustomer Reviews\n");
    if (getTotalStockSold(carStock) == 0) {
        printf("No customer reviews yet.\n");
    } else {
        menu_reviews_print(saleNumber, carInfo, carStock, sale);
    }
}

//EXIT HERE
//confirm user wants to exit or if they want to return to the menu, then save the sales and stock data to files if they do want to exit
static void menu_exit(const saleStruct *sale, const short saleNumber, const carStockStruct *carStock, short *userMenuChoice) {
    const int userExit = getUserYesOrNo("\nAre you sure you want to exit? 'y' or 'n':");
    if (userExit == 1) {
        printf("Exiting...\n");
        saveDataToSalesFile(sale, saleNumber);
        saveDataToCarStockFile(carStock);
    } else {
        *userMenuChoice = MENU_OPTION_RETURN_MENU;
    }
}