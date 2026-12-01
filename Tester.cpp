#include "gtest/gtest.h"
#include "SerialReader.h"
#include "DataCollector.h"


class Serialtest : public ::testing::Test
{
public:

protected:
    SerialReader * serialInstance = SerialReader::GetInstance("/dev/pts/8", 2400);
    std::string data;

};

TEST_F(Serialtest, TestSerialOpen)
{
    // Need admin priviladge
    //EXPECT_TRUE(serialInstance->ListenPort());
}

TEST_F(Serialtest, TestSerialRegister)
{
    EXPECT_FALSE(serialInstance->RegisterCallback(NULL));
    EXPECT_TRUE(serialInstance->RegisterCallback([] (std::string& data){
        std::cout << data << std::endl;
    }));
}

int channelCount = 4;

// Test fixture for DataCollector class
class DataCollectorTest : public ::testing::Test {
protected:
    // Member variables for the test fixture
    DataCollector dataCollector;  // 4 channels for testing
    

    DataCollectorTest() : dataCollector(channelCount) {};
 
};

// Test case to check if DataCollector correctly registers data notification
TEST_F(DataCollectorTest, RegisterDataNotificationTest) 
{
    ASSERT_FALSE(dataCollector.RegisterDataNotification(nullptr));  // Null callback should fail
    ASSERT_TRUE(dataCollector.RegisterDataNotification([](ScaleData data) {
        // Inside the lambda function, you can perform additional assertions
        std::cout<< data.totalWeight << std::endl;
    }));
}


// Test case to check if DataCollector correctly collects data
TEST_F(DataCollectorTest, CollectDataTest) 
{
    ScaleData tempData(0);
    //Test 01
    ASSERT_TRUE(dataCollector.RegisterDataNotification(
        [&tempData](ScaleData data) {
            tempData = std::move(data);
        }
    ));

    //Test 02
    std::string testDataString = "/\nA    :   1000 Kg\nB    :   2000 Kg\nC    :   3000 Kg\nD    :   4000 Kg\nTOTAL:  10000 Kg\n\\";
    ScaleData expectedData(4);
    expectedData.weight[0] = 1000;
    expectedData.weight[1] = 2000;
    expectedData.weight[2] = 3000;
    expectedData.weight[3] = 4000;
    expectedData.totalWeight = 10000;
    dataCollector.CollectData(testDataString);
    EXPECT_EQ(expectedData, tempData);

    //Test 03
    testDataString = "/\nA    :   2000 Kg\nB    :   2000 Kg\nC    :   3000 Kg\nTOTAL:  7000 Kg\n\\";
    ScaleData expectedData2(3);
    expectedData2.weight[0] = 2000;
    expectedData2.weight[1] = 2000;
    expectedData2.weight[2] = 3000;
    expectedData2.totalWeight = 7000;
    dataCollector.CollectData(testDataString);
    EXPECT_EQ(expectedData2, tempData);

    //Test 04
    testDataString = "/TOTAL:  0 Kg\n\\";
    ScaleData expectedData3(0);                
    dataCollector.CollectData(testDataString);
    EXPECT_EQ(expectedData3, tempData);
}       