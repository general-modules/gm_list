# gm_list

`gm_list` 模块是从 Linux 内核中提取出来的，提供了更简单、易用的双向链表接口，适用于 Linux 系统和非 Linux 系统

## 目录结构

```bash
gm_list
├── build/             # 编译输出目录
├── CMakeLists.txt
├── examples/          # 示例代码
│   ├── CMakeLists.txt
│   └── example_list.c
├── gm_list/           # 模块核心源码
│   ├── CMakeLists.txt
│   └── gm_list.h
├── LICENSE
├── README.md
└── user_list/         # 用户链表示例代码
    ├── CMakeLists.txt
    ├── user_list.c
    └── user_list.h
```

## 编译与运行

### 编译

```bash
$ mkdir build
$ cd build
$ cmake ..
$ make
```

编译完成后，`build` 目录结构如下（仅说明关键文件）：

``` bash
build/
└── examples/
    └── example_list # 可执行文件
```

### 运行示例

```bash
$ cd build/examples
$ ./example_list
```

## 移植

将 `gm_list` 目录下的源码文件复制到你的项目目录中，并在代码中包含 `gm_list.hpp` 头文件。
可参考 `gm_list/CMakeLists.txt` 中的写法，将其作为一个独立模块进行编译。

## 注意事项

- 接口行为及返回值请以头文件注释为准

## 问题与建议

有任何问题或建议欢迎提交 [issue](https://github.com/general-modules/gm_list/issues) 进行讨论。
