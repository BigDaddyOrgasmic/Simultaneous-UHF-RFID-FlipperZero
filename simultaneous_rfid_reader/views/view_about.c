#include "view_about.h"

uint32_t uhf_reader_navigation_about_submenu_callback(void* context) {
    UNUSED(context);
    return UHFReaderViewSubmenu;
}

static void about_button(GuiButtonType button, InputType type, void* context) {
    UHFReaderApp* App = context;
    if(type == InputTypeShort) {
        if(button == GuiButtonTypeRight) {
            view_dispatcher_switch_to_view(App->ViewDispatcher, UHFReaderViewAboutInfo);
        } else {
            view_dispatcher_switch_to_view(App->ViewDispatcher, UHFReaderViewAbout);
        }
    }
}

static void about_render_wiring(UHFReaderApp* App) {
    Widget* widget = App->WidgetAbout;
    static const char* flipper_pins[] = {"13 TX", "14 RX", "GND", "5V"};
    static const char* module_pins[] = {"RXD", "TXD", "GND", "VCC"};

    widget_reset(widget);
    widget_add_string_element(
        widget, 64, 1, AlignCenter, AlignTop, FontKeyboard, "YRM100 wiring, power off");
    widget_add_rect_element(widget, 0, 12, 30, 38, 1, false);
    widget_add_rect_element(widget, 98, 12, 30, 38, 1, false);
    widget_add_string_element(widget, 15, 14, AlignCenter, AlignTop, FontKeyboard, "FLIPPER");
    widget_add_string_element(widget, 113, 14, AlignCenter, AlignTop, FontKeyboard, "MODULE");

    for(uint8_t i = 0; i < 4; i++) {
        uint8_t y = 15 + i * 9;
        widget_add_string_element(
            widget, 15, y, AlignCenter, AlignTop, FontKeyboard, flipper_pins[i]);
        widget_add_string_element(
            widget, 113, y, AlignCenter, AlignTop, FontKeyboard, module_pins[i]);
        widget_add_line_element(widget, 31, y + 7, 97, y + 7);
    }
    widget_add_line_element(widget, 92, 20, 97, 23);
    widget_add_line_element(widget, 92, 26, 97, 23);
    widget_add_line_element(widget, 36, 29, 31, 32);
    widget_add_line_element(widget, 36, 35, 31, 32);
    widget_add_string_element(
        widget, 1, 50, AlignLeft, AlignTop, FontKeyboard, "9 3V3 -> EN 2");
    widget_add_string_element(
        widget, 1, 57, AlignLeft, AlignTop, FontKeyboard, "3V3 enables");
    widget_add_button_element(
        widget, GuiButtonTypeRight, "Details", about_button, App);
}

static void about_render_info(UHFReaderApp* App) {
    Widget* widget = App->WidgetAboutInfo;
    widget_reset(widget);
    widget_add_string_element(
        widget, 64, 1, AlignCenter, AlignTop, FontKeyboard, "[YRM100] UHF RFID, fork 1.1.4");
    widget_add_text_scroll_element(
        widget,
        0,
        12,
        128,
        38,
        "\e*Flipper        Module pad\n"
        "pin 1  5V   -> VCC  5 blue\n"
        "pin 8  GND  -> GND  1 red\n"
        "pin 9  3V3  -> EN   2 black\n"
        "pin 13 TX   -> RXD  3 yellow\n"
        "pin 14 RX   <- TXD  4 green\n"
        "EN must be over 1.5V.\n"
        "10k from EN to 3V3 is a\n"
        "safe pull-up.\n"
        "3V3 is not VCC. 5V powers.\n"
        "The app switches OTG on.\n"
        "5V can also come from an\n"
        "external USB supply, GND\n"
        "common. Never 5V on I/O.\n\n"
        "DEFAULTS applied every start:\n"
        "115200, CN1, 12 dBm,\n"
        "antenna internal.\n"
        "CN1 keeps 920-925 MHz,\n"
        "inside the Thai band.\n"
        "12 dBm is enough in hand.\n"
        "20 dBm and 5V only to reach.\n\n"
        "No module found?\n"
        "1 meter pads: GND 0V, VCC 5V,\n"
        "  EN over 1.5V\n"
        "2 TX 13 -> module RXD, and\n"
        "  RX 14 <- module TXD\n"
        "3 use the stock harness and\n"
        "  the PIN1->5 marking\n"
        "4 baud is auto-detected\n\n"
        "Upstream: haffnerriley, M6E/M7E\n"
        "guide and app. YRM100 code by frux-c.");
    widget_add_button_element(widget, GuiButtonTypeLeft, "Wiring", about_button, App);
}

static void about_enter_callback(void* context) {
    about_render_wiring(context);
}

void view_about_alloc(UHFReaderApp* App) {
    App->WidgetAbout = widget_alloc();
    App->WidgetAboutInfo = widget_alloc();
    view_set_context(widget_get_view(App->WidgetAbout), App);
    view_set_context(widget_get_view(App->WidgetAboutInfo), App);
    view_set_enter_callback(widget_get_view(App->WidgetAbout), about_enter_callback);
    about_render_wiring(App);
    about_render_info(App);
    view_set_previous_callback(
        widget_get_view(App->WidgetAbout), uhf_reader_navigation_about_submenu_callback);
    view_set_previous_callback(
        widget_get_view(App->WidgetAboutInfo), uhf_reader_navigation_about_submenu_callback);
    view_dispatcher_add_view(
        App->ViewDispatcher, UHFReaderViewAbout, widget_get_view(App->WidgetAbout));
    view_dispatcher_add_view(
        App->ViewDispatcher, UHFReaderViewAboutInfo, widget_get_view(App->WidgetAboutInfo));
}

void view_about_free(UHFReaderApp* App) {
    view_dispatcher_remove_view(App->ViewDispatcher, UHFReaderViewAboutInfo);
    view_dispatcher_remove_view(App->ViewDispatcher, UHFReaderViewAbout);
    widget_free(App->WidgetAboutInfo);
    widget_free(App->WidgetAbout);
}
