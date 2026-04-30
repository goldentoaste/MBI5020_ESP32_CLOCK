export function createDelayedCall(callback: Function, delay: number) {

    let timeoutId: ReturnType<typeof setTimeout> = -1;

    return () => {
        if (timeoutId !== -1) {
            clearTimeout(timeoutId);
        }
        timeoutId = setTimeout(() => {
            callback();
            timeoutId = -1;
        }, delay);

    };
}