// SPDX-License-Identifier: GPL-2.0-only
#include <linux/device.h>
#include <linux/err.h>
#include <linux/kdev_t.h>
#include <linux/kernel.h>
#include <linux/sysfs.h>
#include <linux/thermal.h>

static int sconfig_val;
static int temp_state_val;

static ssize_t board_sensor_temp_show(struct device *dev,
				      struct device_attribute *attr, char *buf)
{
	static const char *const zones[] = {
		"quiet-therm-usr",
		"sdm-skin-therm-usr",
		"xo-therm-usr",
	};
	struct thermal_zone_device *tz = NULL;
	int temp = 0;
	int i;

	for (i = 0; i < ARRAY_SIZE(zones); i++) {
		tz = thermal_zone_get_zone_by_name(zones[i]);
		if (!IS_ERR(tz)) {
			if (thermal_zone_get_temp(tz, &temp) == 0)
				return scnprintf(buf, PAGE_SIZE, "%d\n", temp);
		}
	}

	return scnprintf(buf, PAGE_SIZE, "35000\n");
}
static DEVICE_ATTR_RO(board_sensor_temp);

static ssize_t sconfig_show(struct device *dev,
			    struct device_attribute *attr, char *buf)
{
	return scnprintf(buf, PAGE_SIZE, "%d\n", sconfig_val);
}

static ssize_t sconfig_store(struct device *dev,
			     struct device_attribute *attr,
			     const char *buf, size_t count)
{
	int val;

	if (kstrtoint(buf, 10, &val))
		return -EINVAL;
	sconfig_val = val;
	return count;
}
static DEVICE_ATTR_RW(sconfig);

static ssize_t temp_state_show(struct device *dev,
			       struct device_attribute *attr, char *buf)
{
	return scnprintf(buf, PAGE_SIZE, "%d\n", temp_state_val);
}

static ssize_t temp_state_store(struct device *dev,
				struct device_attribute *attr,
				const char *buf, size_t count)
{
	int val;

	if (kstrtoint(buf, 10, &val))
		return -EINVAL;
	temp_state_val = val;
	return count;
}
static DEVICE_ATTR_RW(temp_state);

static struct attribute *mi_thermal_message_attrs[] = {
	&dev_attr_board_sensor_temp.attr,
	&dev_attr_sconfig.attr,
	&dev_attr_temp_state.attr,
	NULL,
};

static const struct attribute_group mi_thermal_message_group = {
	.attrs = mi_thermal_message_attrs,
};

void mi_thermal_message_init(struct class *thermal_class)
{
	struct device *dev;
	int ret;

	dev = device_create(thermal_class, NULL, MKDEV(0, 0), NULL,
			    "thermal_message");
	if (IS_ERR(dev)) {
		pr_warn("thermal_message: device_create failed (%ld)\n",
			PTR_ERR(dev));
		return;
	}

	ret = sysfs_create_group(&dev->kobj, &mi_thermal_message_group);
	if (ret)
		pr_warn("thermal_message: sysfs_create_group failed (%d)\n",
			ret);
}
