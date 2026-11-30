#include <unity.h>

#include <cstring>

#include "ApexBridge.h"

class FakeClient : public Client {
public:
    explicit FakeClient(const char *response = "")
        : response_(response), position_(0), connected_(false) {}

    int connect(const char *, uint16_t) override {
        connected_ = true;
        return 1;
    }

    size_t print(const char *value) override {
        const size_t length = value ? __builtin_strlen(value) : 0;
        request_.append(value ? value : "", length);
        return length;
    }

    size_t print(const String &value) override { return print(value.c_str()); }

    size_t println(const char *value) override {
        const size_t written = print(value);
        request_ += "\r\n";
        return written + 2;
    }

    size_t println(const String &value) override { return println(value.c_str()); }

    size_t println(size_t value) override {
        const String text(std::to_string(value));
        return println(text);
    }

    size_t println() override {
        request_ += "\r\n";
        return 2;
    }

    int available() override {
        return static_cast<int>(response_.length() - position_);
    }

    int read() override {
        if (position_ >= response_.length()) {
            return -1;
        }
        return response_[position_++];
    }

    int connected() override { return connected_; }
    void stop() override { connected_ = false; }

    const std::string &request() const { return request_; }

private:
    std::string response_;
    size_t position_;
    bool connected_;
    std::string request_;
};

void test_prepare_url_uses_default_schema() {
    FakeClient client;
    ApexBridge bridge("demo", "/pls/apex", client);

    const String url = bridge.prepareURL("time", "now");

    TEST_ASSERT_EQUAL_STRING("/pls/apex/demo/time/now", url.c_str());
}

void test_prepare_url_accepts_schema_override() {
    FakeClient client;
    ApexBridge bridge("demo", "/pls/apex", client);

    const String url = bridge.prepareURL("other", "sensor", "data");

    TEST_ASSERT_EQUAL_STRING("/pls/apex/other/sensor/data", url.c_str());
}

void test_add_parameter_and_path_update_stored_url() {
    FakeClient client("HTTP/1.1 200 OK\r\nContent-Length: 11\r\n\r\n{\"ok\":true}");
    ApexBridge bridge("demo", "/pls/apex", client);
    bridge.prepareURL("sensor", "data");
    bridge.addPath("latest");
    bridge.addParameter("id", "7");
    bridge.addParameter("format", "json");

    bridge.sendRequest();

    TEST_ASSERT_NOT_EQUAL(nullptr, strstr(client.request().c_str(), "GET /pls/apex/demo/sensor/data/latest?id=7&format=json HTTP/1.1"));
}

void test_add_parameter_and_path_update_supplied_url() {
    FakeClient client;
    ApexBridge bridge("demo", "/pls/apex", client);
    String url = "/custom/resource";

    bridge.addPath(url, "latest");
    bridge.addParameter(url, "id", "7");

    TEST_ASSERT_EQUAL_STRING("/custom/resource/latest?id=7", url.c_str());
}

void test_get_sends_token_and_parses_json_response() {
    FakeClient client("HTTP/1.1 200 OK\r\nContent-Length: 11\r\n\r\n{\"value\":7}");
    ApexBridge bridge("demo", "/pls/apex", client);
    bridge.setToken("test-token");
    bridge.prepareURL("time", "now");

    const DynamicJsonDocument response = bridge.sendRequest();

    TEST_ASSERT_EQUAL_INT(7, response["value"].as<int>());
    TEST_ASSERT_NOT_EQUAL(nullptr, strstr(client.request().c_str(), "GET /pls/apex/demo/time/now HTTP/1.1"));
    TEST_ASSERT_NOT_EQUAL(nullptr, strstr(client.request().c_str(), "Authorization: Bearer test-token"));
    TEST_ASSERT_FALSE(client.connected());
}

void test_post_sends_json_payload_and_parses_response() {
    FakeClient client("HTTP/1.1 200 OK\r\nContent-Length: 11\r\n\r\n{\"saved\":1}");
    ApexBridge bridge("demo", "/pls/apex", client);
    bridge.prepareURL("sensor", "data");
    DynamicJsonDocument payload(128);
    payload["temperature"] = 21;

    const DynamicJsonDocument response = bridge.sendRequest(payload, "POST");

    TEST_ASSERT_EQUAL_INT(1, response["saved"].as<int>());
    TEST_ASSERT_NOT_EQUAL(nullptr, strstr(client.request().c_str(), "POST /pls/apex/demo/sensor/data HTTP/1.1"));
    TEST_ASSERT_NOT_EQUAL(nullptr, strstr(client.request().c_str(), "Content-Type: application/json"));
    TEST_ASSERT_NOT_EQUAL(nullptr, strstr(client.request().c_str(), "{\"temperature\":21}"));
}

void setUp() {}
void tearDown() {}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_prepare_url_uses_default_schema);
    RUN_TEST(test_prepare_url_accepts_schema_override);
    RUN_TEST(test_add_parameter_and_path_update_stored_url);
    RUN_TEST(test_add_parameter_and_path_update_supplied_url);
    RUN_TEST(test_get_sends_token_and_parses_json_response);
    RUN_TEST(test_post_sends_json_payload_and_parses_response);
    return UNITY_END();
}
