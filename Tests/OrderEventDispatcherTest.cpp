#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "Mocks.h"
#include "Service/OrderEventDispatcher.h"

using ::testing::_;
using ::testing::StrictMock;

class OrderEventDispatcherTest : public ::testing::Test {
protected:
    OrderEventDispatcher dispatcher;
};

// ── RED 1: 리스너 없으면 dispatch 해도 아무 일 없음
TEST_F(OrderEventDispatcherTest, NoListeners_DispatchDoesNothing) {
    // 예외 없이 통과해야 함
    EXPECT_NO_THROW(
        dispatcher.dispatch("ORD-001",
                            OrderStatus::RESERVED, OrderStatus::CONFIRMED)
    );
    EXPECT_EQ(dispatcher.listenerCount(), 0);
}

// ── RED 2: 리스너 1개 → onStatusChanged 1회 호출
TEST_F(OrderEventDispatcherTest, OneListener_CalledOnce) {
    StrictMock<MockOrderEventListener> listener;
    dispatcher.addListener(&listener);

    EXPECT_CALL(listener, onStatusChanged(
        "ORD-001", OrderStatus::RESERVED, OrderStatus::CONFIRMED
    )).Times(1);

    dispatcher.dispatch("ORD-001", OrderStatus::RESERVED, OrderStatus::CONFIRMED);
}

// ── RED 3: 리스너 여러 개 → 모두 호출
TEST_F(OrderEventDispatcherTest, MultipleListeners_AllCalled) {
    StrictMock<MockOrderEventListener> l1, l2, l3;
    dispatcher.addListener(&l1);
    dispatcher.addListener(&l2);
    dispatcher.addListener(&l3);

    EXPECT_CALL(l1, onStatusChanged(_, _, _)).Times(1);
    EXPECT_CALL(l2, onStatusChanged(_, _, _)).Times(1);
    EXPECT_CALL(l3, onStatusChanged(_, _, _)).Times(1);

    dispatcher.dispatch("ORD-002", OrderStatus::RESERVED, OrderStatus::REJECTED);
    EXPECT_EQ(dispatcher.listenerCount(), 3);
}

// ── RED 4: 리스너 제거 → 제거된 리스너는 호출 안 됨
TEST_F(OrderEventDispatcherTest, RemoveListener_NotCalledAfterRemoval) {
    StrictMock<MockOrderEventListener> l1, l2;
    dispatcher.addListener(&l1);
    dispatcher.addListener(&l2);
    dispatcher.removeListener(&l1);

    EXPECT_CALL(l2, onStatusChanged(_, _, _)).Times(1);
    // l1은 StrictMock이므로 예상치 않은 호출 시 실패

    dispatcher.dispatch("ORD-003", OrderStatus::PRODUCING, OrderStatus::CONFIRMED);
    EXPECT_EQ(dispatcher.listenerCount(), 1);
}

// ── RED 5: dispatch 파라미터가 리스너에 정확히 전달됨
TEST_F(OrderEventDispatcherTest, Dispatch_ParametersPassedCorrectly) {
    StrictMock<MockOrderEventListener> listener;
    dispatcher.addListener(&listener);

    EXPECT_CALL(listener, onStatusChanged(
        "ORD-20260508-0042",
        OrderStatus::PRODUCING,
        OrderStatus::CONFIRMED
    )).Times(1);

    dispatcher.dispatch("ORD-20260508-0042",
                        OrderStatus::PRODUCING, OrderStatus::CONFIRMED);
}

// ── RED 6: 여러 번 dispatch → 리스너 매번 호출
TEST_F(OrderEventDispatcherTest, MultipleDispatch_ListenerCalledEachTime) {
    StrictMock<MockOrderEventListener> listener;
    dispatcher.addListener(&listener);

    EXPECT_CALL(listener, onStatusChanged(_, _, _)).Times(3);

    dispatcher.dispatch("ORD-001", OrderStatus::RESERVED,  OrderStatus::CONFIRMED);
    dispatcher.dispatch("ORD-002", OrderStatus::RESERVED,  OrderStatus::REJECTED);
    dispatcher.dispatch("ORD-003", OrderStatus::PRODUCING, OrderStatus::CONFIRMED);
}
