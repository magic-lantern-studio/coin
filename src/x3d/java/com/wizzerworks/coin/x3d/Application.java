// COPYRIGHT_BEGIN
//
// The MIT License (MIT)
//
// Copyright (c) 2026 Wizzer Works
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//
//  For information concerning this source file, contact Mark S. Millard,
//  of Wizzer Works at msm@wizzerworks.com.
//
//  More information concerning Wizzer Works may be found at
//
//      http://www.wizzerworks.com
//
// COPYRIGHT_END

package com.wizzerworks.coin.x3d;

import java.io.File;
import java.io.IOException;
import java.io.InputStream;
import java.lang.reflect.InvocationHandler;
import java.lang.reflect.InvocationTargetException;
import java.lang.reflect.Proxy;
import java.util.ArrayList;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Properties;
import java.util.Set;
import java.util.concurrent.BlockingQueue;
import java.util.concurrent.Callable;
import java.util.concurrent.CountDownLatch;
import java.util.concurrent.ExecutionException;
import java.util.concurrent.FutureTask;
import java.util.concurrent.LinkedBlockingQueue;
import java.util.concurrent.TimeUnit;

import org.web3d.x3d.sai.NotSupportedException;

/**
 * Uses Coin in a Java application. Coin and OpenGL are only used by one thread, which
 * does everything that other threads ask for. There is none if Coin has started Java.
 */
final class Application {
    /** The name of the library can be in this system property. */
    private static final String LIBRARY = "com.wizzerworks.coin.library";
    private static final long FRAME = 15; // milliseconds

    private static volatile Thread thread;
    private static final BlockingQueue<FutureTask<?>> TASKS = new LinkedBlockingQueue<>();
    /** Only used by the thread. */
    private static final List<CoinComponent> COMPONENTS = new ArrayList<>();
    private static boolean stopped;

    private Application() {
    }

    // *** The thread

    static synchronized void start() {
        if (thread != null) return;
        loadLibrary();
        CountDownLatch started = new CountDownLatch(1);
        String[] problem = new String[1];
        Thread created = new Thread(() -> {
            try {
                if (!Native.register()) problem[0] = "The program uses Coin already.";
            } catch (UnsatisfiedLinkError missing) {
                problem[0] = "Coin was compiled without HAVE_X3D_JAVA.";
            }
            started.countDown();
            if (problem[0] == null) run();
        }, "Coin");
        created.setDaemon(true);
        created.start();
        waitFor(started);
        if (problem[0] != null) throw new NotSupportedException(problem[0]);
        thread = created;
        // Coin must not be used while the process ends.
        Runtime.getRuntime().addShutdownHook(new Thread(() -> {
            FutureTask<?> last = new FutureTask<>(Application::stop, null);
            TASKS.add(last);
            try {
                last.get(3, TimeUnit.SECONDS);
            } catch (Exception late) {
                return;
            }
        }));
    }

    private static void waitFor(CountDownLatch latch) {
        boolean interrupted = false;
        while (true) {
            try {
                latch.await();
                break;
            } catch (InterruptedException problem) {
                interrupted = true;
            }
        }
        if (interrupted) Thread.currentThread().interrupt();
    }

    private static void loadLibrary() {
        String name = System.getProperty(LIBRARY);
        try {
            if (name == null) {
                // Where it was installed together with the classes.
                Properties properties = new Properties();
                try (InputStream input = Application.class.getResourceAsStream("coin.properties")) {
                    if (input != null) properties.load(input);
                } catch (IOException problem) {
                    properties.clear();
                }
                String installed = properties.getProperty("library");
                if (installed != null && new File(installed).isFile()) name = installed;
            }
            if (name == null) System.loadLibrary("Coin");
            else System.load(new File(name).getAbsolutePath());
        } catch (UnsatisfiedLinkError problem) {
            throw new NotSupportedException("The library of Coin can not be used. Set the property " + LIBRARY
                                            + " to its file name. " + problem.getMessage());
        }
    }

    private static void run() {
        long next = System.nanoTime();
        while (!stopped) {
            try {
                long wait = next - System.nanoTime();
                FutureTask<?> task = TASKS.poll(Math.max(wait, 0), TimeUnit.NANOSECONDS);
                if (task != null) task.run();
                if (stopped || System.nanoTime() < next) continue;
                Native.update();
                for (CoinComponent component : new ArrayList<>(COMPONENTS)) component.drawFrame();
                Handle.releaseUnused();
            } catch (InterruptedException problem) {
                continue;
            } catch (Throwable problem) {
                ScriptRunner.postError(problem);
            }
            // Slow frames are followed by some time for the tasks.
            next = System.nanoTime() + TimeUnit.MILLISECONDS.toNanos(FRAME);
        }
        // Nobody can wait for these any more.
        for (FutureTask<?> task = TASKS.poll(); task != null; task = TASKS.poll()) task.cancel(false);
    }

    private static void stop() {
        for (CoinComponent component : new ArrayList<>(COMPONENTS)) component.close();
        stopped = true;
    }

    static void add(CoinComponent component) {
        COMPONENTS.add(component);
    }

    static void remove(CoinComponent component) {
        COMPONENTS.remove(component);
    }

    /** Whether this is an application, and Coin can not be used by the current thread. */
    static boolean isForeign() {
        return thread != null && Thread.currentThread() != thread;
    }

    /** Does something in the thread of Coin later. */
    static void post(Runnable function) {
        TASKS.add(new FutureTask<>(function, null));
    }

    /** Does something in the thread of Coin, and waits for it. Exceptions are thrown here, too. */
    static <T> T call(long viewer, Callable<T> function) throws Throwable {
        Callable<T> entered = () -> {
            Native.enter(viewer);
            try {
                return function.call();
            } finally {
                Native.leave();
            }
        };
        if (!isForeign()) return entered.call();
        FutureTask<T> task = new FutureTask<>(entered);
        TASKS.add(task);
        if (stopped) task.cancel(false);
        boolean interrupted = false;
        try {
            while (true) {
                try {
                    return task.get();
                } catch (InterruptedException problem) {
                    interrupted = true;
                } catch (ExecutionException problem) {
                    throw addCaller(problem.getCause());
                }
            }
        } finally {
            if (interrupted) Thread.currentThread().interrupt();
        }
    }

    /** The stack trace should also have the place in the program. */
    private static Throwable addCaller(Throwable problem) {
        List<StackTraceElement> trace = new ArrayList<>();
        for (StackTraceElement element : problem.getStackTrace()) trace.add(element);
        for (StackTraceElement element : new Throwable().getStackTrace()) trace.add(element);
        problem.setStackTrace(trace.toArray(new StackTraceElement[0]));
        return problem;
    }

    // *** Objects which are not made by Proxies

    private static final class Guard implements InvocationHandler {
        private final Object object;
        private final long viewer;

        private Guard(Object object, long viewer) {
            this.object = object;
            this.viewer = viewer;
        }

        @Override
        public Object invoke(Object proxy, java.lang.reflect.Method method, Object[] arguments) throws Throwable {
            return call(viewer, () -> {
                try {
                    if (method.getName().equals("equals")) return object.equals(unwrap(arguments[0]));
                    return method.invoke(object, arguments);
                } catch (InvocationTargetException problem) {
                    if (problem.getCause() instanceof Error) throw (Error) problem.getCause();
                    throw (Exception) problem.getCause();
                }
            });
        }
    }

    /** Returns an object which can be used by all threads, if this is an application. */
    static Object guard(Object object, long viewer) {
        if (thread == null) return object;
        Set<Class<?>> types = new LinkedHashSet<>();
        for (Class<?> type = object.getClass(); type != null; type = type.getSuperclass()) {
            for (Class<?> implemented : type.getInterfaces()) types.add(implemented);
        }
        return Proxy.newProxyInstance(Application.class.getClassLoader(), types.toArray(new Class<?>[0]), new Guard(object, viewer));
    }

    static Object guard(Object object) {
        return guard(object, 0);
    }

    static Object unwrap(Object object) {
        if (object == null || !Proxy.isProxyClass(object.getClass())) return object;
        InvocationHandler handler = Proxy.getInvocationHandler(object);
        return handler instanceof Guard ? ((Guard) handler).object : object;
    }
}
