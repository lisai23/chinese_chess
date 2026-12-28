#ifndef ANY_HPP
#define ANY_HPP

#include <memory>
#include <typeinfo>
#include <cstdio>
#include <exception>
#include <string.h>

class bad_cast : public std::exception
{
	public:
	auto what() const noexcept -> const char* override
	{
		return "bad_cast exception";
	}
};

class any
{
	struct type_internal {
		type_internal() = default;
		virtual ~type_internal() = default;
		virtual const std::type_info& get_type() const = 0;
		virtual std::unique_ptr<type_internal> clone() const = 0;
		virtual uint32_t size() const = 0;
	};
	template<class T>
	struct type_impl : public type_internal {
		T data_;
		explicit type_impl(const T& data)
			: data_(data)
		{
		}
		explicit type_impl(T&& data)
			: data_(std::move(data))
		{
		}

		template<class... Args>
		explicit type_impl(Args&&... args)
			: data_(std::forward<Args>(args)...)
		{
		}

		auto get_type() const  -> const std::type_info& override
		{
			return typeid(T);
		}
		auto clone() const -> std::unique_ptr<type_internal> override
		{
			return std::unique_ptr<type_impl>(new type_impl(data_));
		}

		auto size() const -> uint32_t override
		{
			return sizeof(T);
		}
	};

	public:
	any() = default;
	~any() = default;
	any(const any& other)
	{
		if (other.m_data)
		{
			m_data = other.m_data->clone();
		}
	}
	auto operator=(const any& other) -> any&
	{
		if (other.m_data)
		{
			m_data = other.m_data->clone();
		}
		return *this;
	}
	any(any&& other) noexcept
		: m_data(std::move(other.m_data))
	{
	}
	auto operator=(any&& other) noexcept -> any&
	{
		m_data.swap(other.m_data);
		return *this;
	}

	template<class T>
	using decay = typename std::decay<T>::type;
	template<class T, typename std::enable_if<!std::is_same<decay<T>, any>::value, bool>::type = true>
	any(T&& data)
		: m_data(new type_impl<decay<T>>(std::forward<T>( data)))
	{
	}

		

	template<class T, typename std::enable_if<!std::is_same<decay<T>, any>::value, bool>::type = true>
	auto operator=(T&& data) -> any&
	{
		m_data.reset(new type_impl<decay<T>>(std::forward<T>(data)));
		return *this;
	}

	auto operator==(const any &data) const -> bool
	{
		if (data.check_not_null() != check_not_null() || type() != data.type() || memcmp(m_data.get(),data.m_data.get(),m_data->size()) != 0)
		{
			return false;
		}
		return true;
	}

	auto operator!=(const any &data) const -> bool
	{
		if (data.check_not_null() == check_not_null() && type() == data.type() && memcmp(m_data.get(),data.m_data.get(),m_data->size()) == 0)
		{
			return false;
		}
		return true;
	}

	template<class T>
	auto operator==(const T &data) const -> bool
	{
		any tmp(data);
		if (tmp.check_not_null() != check_not_null() || type() != tmp.type() || memcmp(m_data.get(),tmp.m_data.get(),m_data->size()) != 0)
		{
			return false;
		}
		return true;
	}

	template<class T>
	auto operator!=(const T &data) const -> bool
	{
		any tmp(data);
		if (tmp.check_not_null() == check_not_null() && type() == tmp.type() && memcmp(m_data.get(),tmp.m_data.get(),m_data->size()) == 0)
		{
			return false;
		}
		return !check_content<T>(data);
	}

	auto has_value() const -> bool
	{
		return m_data.operator bool();
	}

	auto type() const -> const std::type_info&
	{
		return has_value() ? m_data->get_type() : typeid(void);
	}

	void reset() noexcept
	{
		m_data.reset();
	}

	void swap(any& other)
	{
		m_data.swap(other.m_data);
	}

	template<class T, class... Args>
	void emplace(Args&&... args)
	{
		m_data.reset(new type_impl<decay<T>>(std::forward<Args>(args)...));
	}

	template<class T>
	const T& cast() const
	{
		if (check_type<T>() && check_not_null())
			return static_cast<const type_impl<T>*>(m_data.get())->data_;
		throw bad_cast();
	}

	template<class T>
	T& cast()
	{
		if (check_type<T>() && check_not_null())
			return static_cast<type_impl<T>*>(m_data.get())->data_;
#ifdef QNX_ARM
		throw bad_cast();
#endif
	}

	private:
	template<class T>
	auto check_type() const -> bool
	{
		if (type().hash_code() != typeid(T).hash_code())
		{
			fprintf(stderr,"in file %s:%d\n%s => %s type cast error!\n", __FILE__,__LINE__,type().name(), typeid(T).name());
			return false;
		}
		return true;
	}

	auto check_not_null() const -> bool
	{
		if (!m_data)
		{
			fprintf(stderr,"in file %s:%d\n nullptr data",__FILE__,__LINE__);
			return false;
		}
		return true;
	}

	template<class T>
	auto check_content(const T &data) const -> const bool
	{
		any tmp(data);
		return memcmp(m_data.get(),tmp.m_data.get(),sizeof(data)) == 0;
	}

	std::unique_ptr<type_internal> m_data;
};

inline void swap(any& lhs, any& rhs)
{
	lhs.swap(rhs);
}

template<class T>
auto any_cast(const any& any) -> const T&
{
	return any.template cast<T>();
}

template<class T>
auto any_cast(any& any) -> T&
{
	return any.template cast<T>();
}


#endif //ANY_HPP