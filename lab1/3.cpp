#include <GL/glut.h> // 引入 GLUT/OpenGL 头文件，用于创建窗口和绘图。
#include <iostream> // 引入输入输出流库，用于在控制台输出点坐标。
#include <cstdlib> // 引入通用工具库，用于 abs 函数。

const int WIDTH = 640; // 定义窗口宽度。
const int HEIGHT = 480; // 定义窗口高度。

void drawPoint(int x, int y) { // 定义绘制单个像素点的辅助函数。
    glVertex2i(x, y); // 向 OpenGL 提交一个二维整数坐标点。
    std::cout << x << ", " << y << std::endl; // 在控制台输出当前点坐标。
} // 绘制点函数结束。

void drawMidpointLine(int x1, int y1, int x2, int y2) { // 定义中点画线算法函数。
    int dx = std::abs(x2 - x1); // 计算 x 方向距离的绝对值。
    int dy = std::abs(y2 - y1); // 计算 y 方向距离的绝对值。
    int sx = (x1 < x2) ? 1 : -1; // 判断 x 坐标每次应该增加还是减少。
    int sy = (y1 < y2) ? 1 : -1; // 判断 y 坐标每次应该增加还是减少。
    int x = x1; // 初始化当前点的 x 坐标。
    int y = y1; // 初始化当前点的 y 坐标。

    glBegin(GL_POINTS); // 开始按点方式绘制直线。
    drawPoint(x, y); // 绘制起点。

    if (dx >= dy) { // 当直线斜率绝对值小于等于 1 时，以 x 为主方向递增。
        int d = 2 * dy - dx; // 初始化中点判别式。
        while (x != x2) { // 当 x 坐标尚未到达终点时继续循环。
            x += sx; // 沿 x 主方向前进一步。
            if (d > 0) { // 如果中点位置对应需要选择斜向像素。
                y += sy; // y 方向也前进一步。
                d += 2 * (dy - dx); // 更新选择斜向像素后的判别式。
            } else { // 如果中点位置对应选择水平方向像素。
                d += 2 * dy; // 更新选择水平像素后的判别式。
            } // 判别式判断结束。
            drawPoint(x, y); // 绘制当前计算出的像素点。
        } // x 主方向循环结束。
    } else { // 当直线斜率绝对值大于 1 时，以 y 为主方向递增。
        int d = 2 * dx - dy; // 初始化中点判别式。
        while (y != y2) { // 当 y 坐标尚未到达终点时继续循环。
            y += sy; // 沿 y 主方向前进一步。
            if (d > 0) { // 如果中点位置对应需要选择斜向像素。
                x += sx; // x 方向也前进一步。
                d += 2 * (dx - dy); // 更新选择斜向像素后的判别式。
            } else { // 如果中点位置对应选择竖直方向像素。
                d += 2 * dx; // 更新选择竖直像素后的判别式。
            } // 判别式判断结束。
            drawPoint(x, y); // 绘制当前计算出的像素点。
        } // y 主方向循环结束。
    } // 斜率情况判断结束。

    glEnd(); // 结束点绘制。
} // 中点画线算法函数结束。

void display() { // 定义显示回调函数。
    glClear(GL_COLOR_BUFFER_BIT); // 清除颜色缓冲区。
    glColor3f(1.0f, 0.0f, 0.0f); // 设置绘图颜色为红色。
    glPointSize(3.0f); // 设置点的大小。
    drawMidpointLine(50, 50, 500, 300); // 调用中点画线算法绘制一条直线。
    glFlush(); // 强制执行所有 OpenGL 绘图命令。
} // 显示函数结束。

void init() { // 定义 OpenGL 初始化函数。
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f); // 设置背景颜色为白色。
    glMatrixMode(GL_PROJECTION); // 切换到投影矩阵模式。
    glLoadIdentity(); // 将当前投影矩阵重置为单位矩阵。
    gluOrtho2D(0.0, WIDTH, 0.0, HEIGHT); // 设置二维正交投影范围。
} // 初始化函数结束。

int main(int argc, char** argv) { // 程序入口函数。
    glutInit(&argc, argv); // 初始化 GLUT。
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB); // 设置显示模式为单缓冲和 RGB。
    glutInitWindowSize(WIDTH, HEIGHT); // 设置窗口大小。
    glutInitWindowPosition(100, 100); // 设置窗口初始位置。
    glutCreateWindow("中点画线算法"); // 创建窗口并设置标题。
    init(); // 调用初始化函数。
    glutDisplayFunc(display); // 注册显示回调函数。
    glutMainLoop(); // 进入 GLUT 事件循环。
    return 0; // 程序正常结束。
} // 主函数结束。