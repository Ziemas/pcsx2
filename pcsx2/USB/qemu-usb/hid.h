// SPDX-FileCopyrightText: 2002-2026 PCSX2 Dev Team
// SPDX-License-Identifier: GPL-2.0+

#pragma once
#include <cstdint>

/* include/ui/console.h */
/* keyboard/mouse support */

#define MOUSE_EVENT_LBUTTON 0x01
#define MOUSE_EVENT_RBUTTON 0x02
#define MOUSE_EVENT_MBUTTON 0x04
/* identical to the ps/2 keyboard bits */
#define QEMU_SCROLL_LOCK_LED (1 << 0)
#define QEMU_NUM_LOCK_LED (1 << 1)
#define QEMU_CAPS_LOCK_LED (1 << 2)

#define HID_MOUSE 1
#define HID_TABLET 2
#define HID_KEYBOARD 3

/* scancode without modifiers */
#define SCANCODE_KEYMASK 0xff
/* scancode without grey or up bit */
#define SCANCODE_KEYCODEMASK 0x7f

// Linux KEY_PAUSE define
#define KEY_PAUSE		119

/* "grey" keys will usually need a 0xe0 prefix */
#define SCANCODE_GREY 0x80
#define SCANCODE_EMUL0 0xE0
#define SCANCODE_EMUL1 0xE1
/* "up" flag */
#define SCANCODE_UP 0x80

/* Additional modifiers to use if not catched another way. */
#define SCANCODE_SHIFT 0x100
#define SCANCODE_CTRL 0x200
#define SCANCODE_ALT 0x400
#define SCANCODE_ALTGR 0x800

typedef enum InputEventKind
{
	INPUT_EVENT_KIND_KEY = 0,
	INPUT_EVENT_KIND_BTN = 1,
	INPUT_EVENT_KIND_REL = 2,
	INPUT_EVENT_KIND_ABS = 3,
	INPUT_EVENT_KIND__MAX = 4,
} InputEventKind;

typedef enum KeyValueKind
{
	KEY_VALUE_KIND_NUMBER = 0,
	KEY_VALUE_KIND_QCODE = 1,
	KEY_VALUE_KIND__MAX = 2,
} KeyValueKind;

typedef enum InputAxis
{
	INPUT_AXIS_X = 0,
	INPUT_AXIS_Y = 1,
	INPUT_AXIS__MAX = 2,
} InputAxis;

typedef enum InputButton
{
	INPUT_BUTTON_LEFT = 0,
	INPUT_BUTTON_MIDDLE = 1,
	INPUT_BUTTON_RIGHT = 2,
	INPUT_BUTTON_WHEEL_UP = 3,
	INPUT_BUTTON_WHEEL_DOWN = 4,
	INPUT_BUTTON_SIDE = 5,
	INPUT_BUTTON_EXTRA = 6,
	INPUT_BUTTON__MAX = 7,
} InputButton;

struct InputKeyEvent
{
	unsigned int code;
	bool down;
};

struct InputBtnEvent
{
	InputButton button;
	bool down;
};

struct InputMoveEvent
{
	InputAxis axis;
	int64_t value;
};

struct InputEvent
{
	InputEventKind type;
	union
	{
		InputKeyEvent key;
		InputBtnEvent btn;
		InputMoveEvent rel;
		InputMoveEvent abs;
	} u;
};

typedef struct HIDState HIDState;
typedef void (*HIDEventFunc)(HIDState* s);

typedef void QEMUPutKBDEvent(HIDState* hs, InputEvent* evt);
typedef void QEMUPutLEDEvent(void* opaque, int ledstate);
typedef void QEMUPutMouseEvent(HIDState* hs, InputEvent* evt);

typedef struct HIDPointerEvent
{
	int32_t xdx, ydy; /* relative if it's a mouse, otherwise absolute */
	int32_t dz, buttons_state;
} HIDPointerEvent;

#define QUEUE_LENGTH 16 /* should be enough for a triple-click */
#define QUEUE_MASK (QUEUE_LENGTH - 1u)
#define QUEUE_INCR(v) ((v)++, (v) &= QUEUE_MASK)

typedef struct HIDMouseState
{
	HIDPointerEvent queue[QUEUE_LENGTH];
	int mouse_grabbed;
	QEMUPutMouseEvent* eh_entry;
	HIDEventFunc eh_sync;
} HIDMouseState;

typedef struct HIDKeyboardState
{
	uint32_t keycodes[QUEUE_LENGTH];
	uint16_t modifiers;
	uint8_t leds;
	uint8_t key[16];
	int32_t keys;
	QEMUPutKBDEvent* eh_entry;
} HIDKeyboardState;

struct HIDState
{
	union
	{
		HIDMouseState ptr;
		HIDKeyboardState kbd;
	};
	uint32_t head; /* index into circular queue */
	uint32_t n;
	int kind;
	int32_t protocol;
	uint8_t idle;
	HIDEventFunc event;
};

void hid_init(HIDState* hs, int kind, HIDEventFunc event);
void hid_reset(HIDState* hs);
void hid_free(HIDState* hs);

bool hid_has_events(HIDState* hs);
void hid_set_next_idle(HIDState* hs);
void hid_pointer_activate(HIDState* hs);
int hid_pointer_poll(HIDState* hs, uint8_t* buf, int len);
int hid_keyboard_poll(HIDState* hs, uint8_t* buf, int len);
int hid_keyboard_write(HIDState* hs, uint8_t* buf, int len);
