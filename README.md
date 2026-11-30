# 编程学习笔记

记录编程思想、数据结构与算法，以及 C++ 语法和标准特性的学习笔记。

## 目录

- [编程思想](./programming-concepts/)
- [数据结构](./data-structures/)
- [算法](./algorithms/)
- [C++ 特性](./cpp/)

## 笔记约定

- 每篇笔记聚焦一个主题，文件名使用小写英文和连字符，例如 `smart-pointers.md`。
- 说明概念、适用场景和注意事项；代码示例尽量完整、可读，并注明所需的 C++ 标准。
- C++ 新特性按标准版本归类，例如 `cpp/cpp11/`、`cpp/cpp17/`。
- 内容有较大调整时，在文中注明适用的标准版本或背景，避免旧笔记失去上下文。

当前编程思想笔记：[RAII](./programming-concepts/raii.md)、[智能指针](./programming-concepts/smart-pointers.md)。

## 使用 Git

每次完成一组相关笔记后检查改动并提交：

```bash
git status
git diff
git add <文件或目录>
git commit -m "docs: 添加 RAII 笔记"
```

提交信息建议简洁描述内容；笔记更新可使用 `docs:` 前缀。
