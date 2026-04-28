CC ?= gcc
CFLAGS ?= -std=c99 -Wall -Wextra -Werror -Iinclude
LDFLAGS ?=

BUILD_DIR := build
COMMON_SRC := src/mock_drivers.c src/protocol_drivers.c
EXE :=

ifeq ($(OS),Windows_NT)
EXE := .exe
MKDIR_P = if not exist $(BUILD_DIR) mkdir $(BUILD_DIR)
RM_RF = if exist $(BUILD_DIR) rmdir /s /q $(BUILD_DIR)
else
MKDIR_P = mkdir -p $(BUILD_DIR)
RM_RF = rm -rf $(BUILD_DIR)
endif

TARGETS := uart spi i2c can lin ethernet usb modbus ble wifi zigbee lora mqtt
BINARIES := $(addprefix $(BUILD_DIR)/,$(addsuffix _example$(EXE),$(TARGETS)))

.PHONY: all clean $(TARGETS)
.PHONY: ble_pc ble_embedded

all: $(BINARIES)

$(BUILD_DIR):
	$(MKDIR_P)

$(BUILD_DIR)/%_example$(EXE): src/%_example.c $(COMMON_SRC) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

uart: $(BUILD_DIR)/uart_example$(EXE)
spi: $(BUILD_DIR)/spi_example$(EXE)
i2c: $(BUILD_DIR)/i2c_example$(EXE)
can: $(BUILD_DIR)/can_example$(EXE)
lin: $(BUILD_DIR)/lin_example$(EXE)
ethernet: $(BUILD_DIR)/ethernet_example$(EXE)
usb: $(BUILD_DIR)/usb_example$(EXE)
modbus: $(BUILD_DIR)/modbus_example$(EXE)
ble: $(BUILD_DIR)/ble_example$(EXE)
ble_pc: $(BUILD_DIR)/ble_example$(EXE)
ble_embedded: src/ble_example.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -DBLE_PLATFORM_EMBEDDED $< $(COMMON_SRC) -o $(BUILD_DIR)/ble_example_embedded$(EXE) $(LDFLAGS)
wifi: $(BUILD_DIR)/wifi_example$(EXE)
zigbee: $(BUILD_DIR)/zigbee_example$(EXE)
lora: $(BUILD_DIR)/lora_example$(EXE)
mqtt: $(BUILD_DIR)/mqtt_example$(EXE)

clean:
	$(RM_RF)
