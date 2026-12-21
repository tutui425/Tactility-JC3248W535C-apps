#include <tt_app.h>
#include <tt_lvgl_toolbar.h>
#include <Tactility/app/imageviewer/ImageViewer.h>

#include <dirent.h>
#include <strings.h>
#include <string>
#include <vector>
#include <algorithm>

static std::vector<std::string> images;

static bool is_image(const char* name) {
    const char* dot = strrchr(name, '.');
    if (!dot) return false;
    return !strcasecmp(dot, ".jpg") || !strcasecmp(dot, ".jpeg") ||
           !strcasecmp(dot, ".png") || !strcasecmp(dot, ".bmp");
}

static void open_image(lv_event_t* event) {
    auto* path = static_cast<std::string*>(lv_event_get_user_data(event));
    if (path && !path->empty()) {
        tt::app::imageviewer::start(*path);
    }
}

static void scan_directory(const char* path) {
    images.clear();
    DIR* dir = opendir(path);
    if (!dir) return;
    struct dirent* entry;
    while ((entry = readdir(dir)) != nullptr) {
        if (entry->d_type != DT_REG || !is_image(entry->d_name)) continue;
        images.emplace_back(std::string(path) + "/" + entry->d_name);
    }
    closedir(dir);
    std::sort(images.begin(), images.end());
}

static void on_show_app(AppHandle app, void*, lv_obj_t* parent) {
    lv_obj_t* toolbar = tt_lvgl_toolbar_create_for_app(parent, app);
    lv_obj_align(toolbar, LV_ALIGN_TOP_MID, 0, 0);

    lv_obj_t* title = lv_label_create(parent);
    lv_label_set_text(title, "Galeria - imagens encontradas");
    lv_obj_align(title, LV_ALIGN_TOP_LEFT, 12, 54);

    // A raiz do Tactility apresenta os pontos de montagem como diretórios.
    // A primeira versão lista imagens nos diretórios imediatamente abaixo de "/".
    images.clear();
    DIR* root = opendir("/");
    if (root) {
        struct dirent* mount;
        while ((mount = readdir(root)) != nullptr) {
            if (mount->d_name[0] == '.') continue;
            std::string base = std::string("/") + mount->d_name;
            DIR* dir = opendir(base.c_str());
            if (!dir) continue;
            struct dirent* entry;
            while ((entry = readdir(dir)) != nullptr) {
                if (entry->d_type == DT_REG && is_image(entry->d_name)) {
                    images.emplace_back(base + "/" + entry->d_name);
                }
            }
            closedir(dir);
        }
        closedir(root);
    }
    std::sort(images.begin(), images.end());

    lv_obj_t* list = lv_list_create(parent);
    lv_obj_set_size(list, 296, 350);
    lv_obj_align(list, LV_ALIGN_TOP_MID, 0, 82);

    if (images.empty()) {
        lv_obj_t* empty = lv_label_create(list);
        lv_label_set_text(empty, "Nenhuma imagem encontrada.\nColoque JPG, PNG ou BMP\nnos diretórios do cartão SD.");
        lv_obj_set_width(empty, 270);
        lv_obj_set_style_pad_all(empty, 12, 0);
    } else {
        for (auto& path : images) {
            const char* name = strrchr(path.c_str(), '/');
            name = name ? name + 1 : path.c_str();
            lv_obj_t* button = lv_list_add_button(list, NULL, name);
            lv_obj_add_event_cb(button, open_image, LV_EVENT_CLICKED, &path);
        }
    }
}

int main(int argc, char* argv[]) {
    tt_app_register((AppRegistration) {
        .onShow = on_show_app
    });
    return 0;
}
