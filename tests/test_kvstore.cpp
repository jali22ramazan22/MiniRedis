#include "kvstore.hpp"
#include <doctest/doctest.h>

TEST_CASE("KVStore - Базовые операции и поток данных") {
  KVStore store;

  SUBCASE("SET и GET: сохранение и успешное получение значений") {
    store.set("user:1", "jalil");
    store.set("status", "active");

    auto user = store.get("user:1");
    REQUIRE(user.has_value());
    CHECK(user.value() == "jalil");

    auto status = store.get("status");
    REQUIRE(status.has_value());
    CHECK(status.value() == "active");
  }

  SUBCASE("GET: запрос несуществующего ключа") {
    auto val = store.get("non_existent_key");
    CHECK_FALSE(val.has_value());
    CHECK(val == std::nullopt);
  }

  SUBCASE("EXISTS: проверка наличия ключей") {
    store.set("framework", "actix");

    CHECK(store.exists("framework") == true);
    CHECK(store.exists("missing_key") == false);
  }

  SUBCASE("DEL: удаление элементов") {
    store.set("temp_key", "12345");

    CHECK(store.exists("temp_key") == true);

    bool deleted = store.del("temp_key");
    CHECK(deleted == true);

    CHECK(store.exists("temp_key") == false);
    CHECK(store.get("temp_key") == std::nullopt);

    CHECK(store.del("temp_key") == false);
  }

  SUBCASE("Перезапись значения по существующему ключу") {
    store.set("counter", "1");
    CHECK(store.get("counter").value_or("") == "1");

    store.set("counter", "2");
    CHECK(store.get("counter").value_or("") == "2");
  }
}