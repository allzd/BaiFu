
## GPIO的封装操作（2026.12.12）
主要涉及到的就是公共基类`OutputPin`，GPIO继承`GpioOutputPin`以及LED层`LedController`的这种设计思想。

| 类名 | 命名空间归属 | 说明 |
| --- | --- | --- |
| `OutputPin` | `baifu` | 提供基本的接口设计，后续即便是拓展成其他类型（如I2C总线的外设接口）修改起来也是非常方便的|
| `GpioOutputPin` | `baifu::pin` | 继承自`OutputPin`，实现具体的GPIO外设操作下的输出引脚控制 |
| `LedController` | `baifu::controller` | 在`GpioOutputPin`的基础上实现了LED最基本的闪烁任务。 |

开发的过程中，涉及到了很多之前学习但是忘记很多的，比如c++中初始化列表，纯虚函数以及cmake工程中添加文件等基本操作。